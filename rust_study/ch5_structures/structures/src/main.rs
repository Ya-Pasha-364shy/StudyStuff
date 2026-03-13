// для того, чтобы определить структуру, нужно указать ключ. слово struct
struct User {
    // атрибуты пользовательского типа называются "поля"
    username: String,
    email: String,
    sign_in_count: u64,
    active: bool,
}

// кортежная структура - у неё полей нет имени, есть только типы.
// Они полезны, когда вы хотите дать всему кортежу имя и сделать кортеж типом, отличающимся
// от других кортежей:
struct Color(i32, i32, i32); // r, g, b
struct Point(i32, i32, i32); // x, y, z

// unit-подобные структуры без полей - это структуры, у которых нет никаких полей !
// ведут себя аналогично (), типу unit, пустому типу.
// Они бывают полезны в ситуациях, когда нужно реализовать типаж в каком-либо типе, но у вас
// нет данных, которые вы хотите хранить в самом типе

fn main() {
    // объявление объекта типа User
    let mut user1 = User {
        email: String::from("someone@example.com"),
        username: String::from("someusername"),
        active: true,
        sign_in_count: 1
    };
    // изменения значения в поле
    user1.email = String::from("anotheremail@example.com");
    // Обратите внимание, что весь экземпляр должен быть изменяемым.

    let user2 = build_user("helloworld@exmaple.com".to_string(), "Pavel".to_string());
    let user3 = User {
        email : String::from("anotherone@example.com"),
        username : String::from("Andrew"),
        ..user2 // эта строчка означает скопировать те же ОСТАЛЬНЫЕ значения полей из user2
    };

    // это разные типы, поскольку они являются экземплярами разных кортежных структур
    let black = Color(0, 0, 0);
    let origin = Point(0, 0, 0);
}

// эта функция создает нового пользователя используя параметры
fn build_user(email: String, username: String) -> User {
    // но это утомительно
    // User {
    //     email: email,
    //     username: username,
    //     active: true,
    //     sign_in_count: 1
    // }
    // к счастью есть возможность использовать имена параметров без
    // указания полей, которые они инициализируют, если эти имена совпадают:
    User {
        email,
        username,
        active: true,
        sign_in_count: 1
    }
}