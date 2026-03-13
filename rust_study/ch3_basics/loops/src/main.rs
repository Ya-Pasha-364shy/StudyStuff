fn main() {
    let mut counter = 0;
    let result = loop {
        counter += 1;
        if counter == 10 {
            break counter * 2;
        }
    };
    // завершаем инструкцию выше с помощью `;`, включающая в
    // себя выражения, которая выполняет присваивание. 
    println!("The result is {result}");

    // условные циклы while:
    let mut number = 3;
    while number != 0 {
        println!("The number is {number}");
        number = number - 1;
    }

    // Циклы с метками позволяют обращаться к внешнему циклу из
    // вложенных.
    let mut count = 0;
    'counting_up: loop {
        println!("The count is {count}");
        let mut remaining = 10;

        loop {
            println!("remaining = {remaining}");
            if remaining == 9 {
                break;
            }
            if count == 2 {
                break 'counting_up;
            }
            remaining -= 1;
        }
        count += 1;
    }
    println!("End count = {count}");

    // итерация по элементам коллекции через цикл.
    // В данном случае используется массив (array), 
    // эта коллекция не может изменять размер.
    let a = [10, 20, 30, 40, 50];
    let mut index = 0;

    while index < 5 {
        println!("the value is: {}", a[index]);
        index += 1;
    }
    
    // аналогичная итерация через цикл for-each:
    // он более безопасный, так как не использует внешнего счётчика, значение которого
    // может стать больше определённого и спровоцировать ошибку в runtime
    for element in a {
        println!("The value is: {}", element);
    }

    // посчитать в обратном отсчёте от 4 не включительно до 1 включительно.
    for number in (1..4).rev() {
        println!("{number}!");
    }
    println!("LIFTOFF!");
}
