#include "support.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLES 65536

void check_arguments(int argc, int least, int most, const char *usage) {
  int count = argc - 1;
  if (count < least || count > most) {
    fprintf(stderr, "usage: %s\n", usage);
    exit(2);
  }
}

void fail(const char *message) {
  fprintf(stderr, "%s\n", message);
  exit(1);
}

void check(int err) {
  if (err == UNET_OK) return;
  if (err == UNET_ERR_TIMEOUT) fail("the node did not answer in time");
  if (err == UNET_ERR_CLOSED) fail("the socket is closed");
  if (err == UNET_ERR_CONNECTION_LOST) fail("the connection to the node was lost");
  if (err == UNET_ERR_PARAM_UNAVAILABLE) fail("the agent does not have the parameter");
  if (err == UNET_ERR_AUTH_FAILURE) fail("the node denied the call");
  fail("the call failed");
}

static void not_a_number(const char *text) {
  fprintf(stderr, "%s is not a number\n", text);
  exit(1);
}

/* Reads a whole number that fits an int. Returns false if the text is not one. */
static bool whole_number_from_text(const char *text, int *value) {
  char *end = NULL;
  long number = strtol(text, &end, 10);
  if (*text == '\0' || *end != '\0' || number < INT_MIN || number > INT_MAX) return false;
  *value = (int)number;
  return true;
}

double number(const char *text) {
  char *end = NULL;
  double value = strtod(text, &end);
  if (*text == '\0' || *end != '\0') not_a_number(text);
  return value;
}

int whole_number(const char *text) {
  int value = 0;
  if (!whole_number_from_text(text, &value)) not_a_number(text);
  return value;
}

bool address_from_text(const char *text, int32_t *address) {
  int value = 0;
  if (!whole_number_from_text(text, &value)) return false;
  *address = value;
  return true;
}

void agent_and_index(const char *text, char *name, int32_t *index) {
  size_t length = strcspn(text, "[");
  if (length > 63) length = 63;
  memcpy(name, text, length);
  name[length] = '\0';
  *index = -1;
  if (text[length] == '[') {
    char digits[16];
    snprintf(digits, sizeof(digits), "%s", text + length + 1);
    size_t last = strlen(digits);
    if (last > 0 && digits[last - 1] == ']') digits[last - 1] = '\0';
    *index = whole_number(digits);
  }
}

bool set_from_text(const AgentID *agent, const char *name, int32_t index, const char *text) {
  /* A setter such as AgentID_setDouble() is for a parameter without an index. It is short for
     the indexed setter with FJAGE_NO_INDEX as the index, so one call serves both cases here. */
  if (index < 0) index = FJAGE_NO_INDEX;
  char *end = NULL;
  double number = strtod(text, &end);
  if (*text != '\0' && *end == '\0')
    return AgentID_setIndexedDouble(agent, name, index, number, NULL, NULL);
  if (strcmp(text, "true") == 0)
    return AgentID_setIndexedBool(agent, name, index, true, NULL, NULL);
  if (strcmp(text, "false") == 0)
    return AgentID_setIndexedBool(agent, name, index, false, NULL, NULL);
  return AgentID_setIndexedString(agent, name, index, text, NULL);
}

void print_value(const Map *map, const char *name) {
  fjage_FieldType type;
  bool flag = false;
  int64_t whole = 0;
  double number = 0;
  if (!Map_getType(map, name, &type)) printf("%s = no value\n", name);
  else if (type == FJAGE_BOOL && Map_getBool(map, name, &flag))
    printf("%s = %s\n", name, flag ? "true" : "false");
  else if ((type == FJAGE_INT32 || type == FJAGE_INT64) && Map_getLong(map, name, &whole))
    printf("%s = %lld\n", name, (long long)whole);
  else if ((type == FJAGE_FLOAT || type == FJAGE_DOUBLE) && Map_getDouble(map, name, &number))
    printf("%s = %g\n", name, number);
  else if (type == FJAGE_STRING) printf("%s = %s\n", name, Map_getString(map, name));
  /* A value of a Java class such as an agent or a date reads as a map, and as its text or number
     when one is asked for. */
  else if (type == FJAGE_MAP && Map_getString(map, name) != NULL)
    printf("%s = %s\n", name, Map_getString(map, name));
  else if (type == FJAGE_MAP && Map_getLong(map, name, &whole))
    printf("%s = %lld\n", name, (long long)whole);
  else printf("%s = an array or a map\n", name);
}

/* Reads the numbers of one line into `numbers`, and returns how many there are, or -1 if the
   line holds anything else or more than two numbers. */
static int numbers_of_line(const char *line, float numbers[2]) {
  int count = 0;
  for (;;) {
    char *end = NULL;
    float value = strtof(line, &end);
    if (end == line) break;
    if (count == 2) return -1;
    numbers[count++] = value;
    line = end;
  }
  return line[strspn(line, " \t\r\n")] == '\0' ? count : -1;
}

FloatArray read_signal(void) {
  /* A complex signal holds the real and imaginary part of each sample in turn. */
  static float samples[2 * MAX_SAMPLES];
  size_t count = 0;
  int width = 0;
  char line[256];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    float numbers[2];
    int found = numbers_of_line(line, numbers);
    if (found == 0) continue;
    if (found < 0 || (strchr(line, '\n') == NULL && !feof(stdin)))
      fail("each line of a signal holds one or two numbers");
    if (width == 0) width = found;
    if (found != width) fail("the samples of a signal are all real or all complex");
    if (count == MAX_SAMPLES) fail("the signal is too long");
    samples[width * count] = numbers[0];
    if (width == 2) samples[2 * count + 1] = numbers[1];
    count++;
  }
  return width == 2 ? ComplexFloats(samples, count) : Floats(samples, count);
}

void print_signal(FloatArray signal) {
  for (size_t i = 0; i < signal.length; i++) {
    if (signal.isComplex) printf("%.9g %.9g\n", signal.data[2 * i], signal.data[2 * i + 1]);
    else printf("%.9g\n", signal.data[i]);
  }
}
