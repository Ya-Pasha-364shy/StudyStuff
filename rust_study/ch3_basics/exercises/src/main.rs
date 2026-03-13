// FOR EXERCISE #1
fn from_celcius_to_farenheit(c: i32) -> i32 {
    (c as f64 * (9.0 / 5.0)).round() as i32 + 32
}

fn from_farenheit_to_celcius(fr: i32) -> i32 {
    ((fr - 32) as f64 * (5.0 / 9.0)).round() as i32
}

// FOR EXERCISE #2
const MAX_FIB_LENGTH: usize = 200;

fn fib_prep(a: &mut [u128; MAX_FIB_LENGTH]) {
    // база
    a[0] = 0;
    a[1] = 1;
    a[2] = 1;
    
    // рекурентный переход
    for i in 3..MAX_FIB_LENGTH {
        match a[i-1].checked_add(a[i-2]) {
            Some(v) => a[i] = v,
            None => {
                println!("Overflow occurs at {i} index, stopping.");
                break;
            }
        }
    }
}

fn fib(a: &[u128; MAX_FIB_LENGTH], n: usize) -> u128 {
    assert!(n > 0 && n <= MAX_FIB_LENGTH);
    a[n - 1]
}

fn main() {
    // exercise 1: convert temp from celcius to farenheit
    let cur_temp: i32 = -12; // °С
    let cur_temp = from_celcius_to_farenheit(cur_temp);
    println!("Current temperature in Moscow = {cur_temp} °F");
    let cur_temp = from_farenheit_to_celcius(cur_temp);
    println!("Current temperature in Moscow = {cur_temp} °С");

    // exercise 2: generate N number of Fibonacci 
    let mut a = [0; MAX_FIB_LENGTH];
    fib_prep(&mut a);
    println!("Third fib number: {}", fib(&a, 11));
}