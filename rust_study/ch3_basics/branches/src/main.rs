fn main() {
    let mut number = 3;
    if number < 5 {
        println!("Condition was true");
    } else {
        println!("Condition was false");
    }

    // условные выражения должны возвращать значения:
    // Следующий код вызовет ошибку (expected `bool`, found integer):
    // mismatched types
    /*
    if number {
        println!("Number is {number}");
    }
    */
    // вместо этого стоит написать:
    if number != 0 {
        println!("Number is {number}");
    }

    number = 6;
    println!("Number is {number} at now");

    // много-условное ветвление
    if number % 4 == 0 {
        println!("Number is divisible by 4");
    } else if number % 3 == 0 {
        println!("Number is divisible by 3");
    } else if number % 2 == 0 {
        println!("Number is divisible by 2");
    } else {
        println!("Number is not divisible by 4,3, or 2");
    }

    // if в инструкции let:
    let condition = true;
    // см. variables_and_mutable/main.rs Там сказано, что в блоках { }
    // могут быть определены выражения. Так и тут. 
    let number = if condition { 5 } else { 6 };
    println!("The value of number is: {number}");

    // но если мы бы написали так:
    // let number = if condition { 5 } else { "six" };
    // то это повлекло ошибку. Помните, что блоки кода в результате вычисления принимают значение
    // последующего в них выражения. В данном случае значение всего if-выражения
    // зависит от того, какой блок кода исполняется. Это означает, что значения, которые
    // потенциально будут результатами из каждого ветвления if, *должны иметь одинаковый тип* !.
    // Другими словами, если каждый блок из if-условия возвращает, то if также возвращает значение,
    // а так как языке статически типизированный, то допускается лишь один тип возврата.
    // Rust должен знать во время компиляции, какой тип у переменной number
}
