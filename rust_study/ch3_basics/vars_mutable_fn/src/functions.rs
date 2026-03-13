
fn main() {
    another_func(5);
    another_function(6, 7);
    print_labeled_meansurement(8, 'h');

    let mut x = five();
    println!("x is eq: {x}");

    x = plus_one(x);
    println!("x is eq after +1: {x}");
}

/* Функции без возвращаемого значения */

// функция может быть объявлена и определена где угодно
fn another_func(x: i32) {
    println!("Value of x is: {}", x);
}

fn another_function(x: i32, y: i32) {
    println!("Value of x is: {}", x);
    println!("Value of y is: {}", y);
}

// char в Rust занимает 4 байта для того,
// чтобы можно было положить туда не только ASCII
// Но и Unicode, например.
fn print_labeled_meansurement(value : i32, unit_label: char) {
    println!("The measurement is: {value}{unit_label}");
}

/* Функции с возвращаемым значением */
fn five() -> i32 {
    5
}

fn plus_one(x: i32) -> i32 {
    x + 1
}