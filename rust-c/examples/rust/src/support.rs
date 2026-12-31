//! Support code for the examples: command-line arguments, and reading and
//! printing values and signals. A program does not need any of this to use
//! UnetSockets.

use std::str::FromStr;
use unetsocket::{Complex, FloatArray, FromValue, Value};

/// The arguments of the program, after its name. Prints the usage and ends
/// the program if their number is not between `least` and `most`.
pub fn arguments(usage: &str, least: usize, most: usize) -> Vec<String> {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if args.len() < least || args.len() > most {
        eprintln!("usage: {usage}");
        std::process::exit(2);
    }
    args
}

/// The number that an argument holds. Ends the program if it is not a number.
pub fn number<T: FromStr>(text: &str) -> T {
    match text.parse() {
        Ok(number) => number,
        Err(_) => fail(&format!("{text} is not a number")),
    }
}

/// Prints a message and ends the program.
pub fn fail(message: &str) -> ! {
    eprintln!("{message}");
    std::process::exit(1);
}

/// Splits `phy[1]` into `phy` and 1. Without an index, the index is -1.
pub fn agent_and_index(text: &str) -> (&str, i32) {
    match text.split_once('[') {
        Some((name, index)) => (name, number(index.strip_suffix(']').unwrap_or(index))),
        None => (text, -1),
    }
}

/// The value that a text stands for: a whole number, a number, true or
/// false, or else the text itself.
pub fn value_from_text(text: &str) -> Value {
    if let Ok(number) = text.parse::<i64>() {
        return Value::from(number);
    }
    if let Ok(number) = text.parse::<f64>() {
        return Value::from(number);
    }
    if let Ok(flag) = text.parse::<bool>() {
        return Value::from(flag);
    }
    Value::from(text)
}

/// A value as text to print.
pub fn text_from_value(value: &Value) -> String {
    match value {
        Value::Null => "no value".to_string(),
        Value::Bool(flag) => flag.to_string(),
        Value::Int(number) => number.to_string(),
        Value::Float(number) => number.to_string(),
        Value::String(text) => text.clone(),
        // A value of a Java class such as an agent or a date reads as a map,
        // and as its text or number when one is asked for.
        other => String::from_value(other)
            .or_else(|| i64::from_value(other).map(|number| number.to_string()))
            .unwrap_or_else(|| "an array or a map".to_string()),
    }
}

/// Reads a signal from standard input, one sample to a line. A line with two
/// numbers is a complex sample, and a line with one number is a real sample.
/// Ends the program if a line holds anything else, or if the lines are not
/// all of one kind.
pub fn read_signal() -> FloatArray {
    let mut real: Vec<f32> = Vec::new();
    let mut complex: Vec<Complex<f32>> = Vec::new();
    for line in std::io::stdin().lines() {
        let line = line.unwrap_or_else(|_| fail("standard input is not text"));
        let numbers: Vec<f32> = line.split_whitespace().map(number).collect();
        match numbers[..] {
            [] => continue,
            [re] => real.push(re),
            [re, im] => complex.push(Complex::new(re, im)),
            _ => fail("each line of a signal holds one or two numbers"),
        }
        if !real.is_empty() && !complex.is_empty() {
            fail("the samples of a signal are all real or all complex");
        }
    }
    if complex.is_empty() {
        FloatArray::Real(real)
    } else {
        FloatArray::Complex(complex)
    }
}

/// Prints a signal, one sample to a line, in the form that `read_signal()` reads.
pub fn print_signal(signal: &FloatArray) {
    match signal {
        FloatArray::Complex(samples) => {
            for sample in samples {
                println!("{} {}", sample.re, sample.im);
            }
        }
        FloatArray::Real(samples) => {
            for sample in samples {
                println!("{sample}");
            }
        }
    }
}
