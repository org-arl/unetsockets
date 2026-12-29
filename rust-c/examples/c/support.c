#include "support.h"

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

double number(const char *text) {
  char *end = NULL;
  double value = strtod(text, &end);
  if (*text == '\0' || *end != '\0') {
    fprintf(stderr, "%s is not a number\n", text);
    exit(1);
  }
  return value;
}

int whole_number(const char *text) {
  char *end = NULL;
  long value = strtol(text, &end, 10);
  if (*text == '\0' || *end != '\0') {
    fprintf(stderr, "%s is not a whole number\n", text);
    exit(1);
  }
  return (int)value;
}

int32_t address_from_text(const char *text) {
  char *end = NULL;
  long address = strtol(text, &end, 10);
  return *text != '\0' && *end == '\0' ? (int32_t)address : -1;
}

void agent_and_index(const char *text, char *name, int32_t *index) {
  char digits[16];
  name[0] = '\0';
  int parts = sscanf(text, "%63[^[][%15[^]]]", name, digits);
  *index = parts == 2 ? whole_number(digits) : -1;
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
  else printf("%s = an array or a map\n", name);
}

FloatArray read_signal(void) {
  /* A complex signal holds the real and imaginary part of each sample in turn. */
  static float samples[2 * MAX_SAMPLES];
  size_t count = 0;
  bool complex = false;
  char line[128];
  while (count < MAX_SAMPLES && fgets(line, sizeof(line), stdin) != NULL) {
    float re = 0, im = 0;
    int numbers = sscanf(line, "%f %f", &re, &im);
    if (numbers == 2) {
      complex = true;
      samples[2 * count] = re;
      samples[2 * count + 1] = im;
      count++;
    } else if (numbers == 1) {
      samples[count] = re;
      count++;
    }
  }
  return complex ? ComplexFloats(samples, count) : Floats(samples, count);
}

void print_signal(FloatArray signal) {
  for (size_t i = 0; i < signal.length; i++) {
    if (signal.isComplex) printf("%.9g %.9g\n", signal.data[2 * i], signal.data[2 * i + 1]);
    else printf("%.9g\n", signal.data[i]);
  }
}
