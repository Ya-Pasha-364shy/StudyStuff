// *добавлено после ошибок при выводе*
#[derive(Debug)]
struct Rectangle {
    width: u32,
    height: u32,
}

impl Rectangle {
    // &self - это ссылка на объект структуры, для которого этот метод будет вызываться.
    fn area(&self) -> u32 {
        self.width * self.height
    }

    fn can_hold(&self, other: &Rectangle) -> bool {
        self.width > other.width && self.height > other.height
    }

    // это связанная ф-ия, поскольку она присоединена к структуре, но она
    // остаётся ф-ией, а не методом, потому что у неё нет экземпляра структуры, с которой можно работать.
    // Аналог: String::from
    fn square(size: u32) -> Rectangle {
        Rectangle { width: size, height: size }
    }
}

fn main() {
    let rect1 = Rectangle { width: 30, height: 50 };
    println!("Square of rectangle equals {} square pixels (by fn)", area(&rect1));
    
    // если же теперь мы попробуем вывести этот объект, то получим ошибку
    // println!("Rectangle is {}", rect1);
    // error[E0277]: `Rectangle` doesn't implement `std::fmt::Display`
    // = note: in format strings you may be able to use `{:?}` (or {:#?} for prettyprint instead
    // если попробовать вывести через указанные спецификатора, то мы всё равно получим ошибку:
    // println!("Rectangle is {:?}", rect1);
    // Размещение указанного спецификатора внутри фигурных скобок говорит макрокоманде println! о том,
    // что мы хотим использовать выходной формат под называнием Debug. Типаж Debug даёт возможность
    // печатать структуру в полезном для разработчиков виде, благодаря которому видно её значение во время отладки:

    // Rectangle is Rectangle { width: 30, height: 50 }
    println!("Rectangle is {:?}", rect1);

    // когда есть более крупные структуры, то лучше использовать {:#?} для более лучшего чтения:
    // rect1 is Rectangle {
    //     width: 30,
    //     height: 50,
    // }
    println!("rect1 is {:#?}", rect1);

    // #[derive(Debug)] - это типаж. У языка Rust есть много типажей, которые добавляют полезные свойства в
    // пользовательские типы. Они описаны в приложении B, в конце книги.
    println!("Square of rectangle equals {} square pixels (by method)", rect1.area());


    let rect2 = Rectangle { width: 10, height: 40 };
    let rect3 = Rectangle { width: 60, height: 45 };

    println!("Could rect1 can hold inside rect2 ? Answer: {}", rect1.can_hold(&rect2));
    println!("Could rect1 can hold inside rect3 ? Answer: {}", rect1.can_hold(&rect3));

    let square1 = Rectangle::square(3);
    println!("square1 is {:#?}", square1);

}

fn area(rect: &Rectangle) -> u32 {
    rect.width * rect.height
}
