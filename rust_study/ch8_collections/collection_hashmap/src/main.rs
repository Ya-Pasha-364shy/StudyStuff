use std::collections::HashMap;

fn main() {
    let mut scores = HashMap::new();
    scores.insert(String::from("Blue"), 10);
    scores.insert(String::from("Yellow"), 50);

    // Ещё мы можем построить хэш-таблицу вот так:
    let teams = vec![String::from("Blue"), String::from("Yellow")];
    let init_scores = vec![10, 50];
    // teams.iter().zip(init_scores.iter()) - эта часть превращает два массива
    // в набор кортежей, в каждом значении которого содержатся пары по соответсвующим индексам
    // из двух массивов: [(Blue, 10), (Yellow, 50)]
    // Метод collect превращает это в хэш.
    // Здесь аннотация HashMap<_,_> необходима, потому что метод collect может
    // производить сборку в целый ряд разных структур данных, и языке Rust не знает, чего
    // вы хотите, если её не укажете. _ (подчеркивание) позволяет Rust логически вывести тип.
    let mut scores: HashMap<_,_> = teams.iter().zip(init_scores.iter()).collect();

    // Для типов, реализующих типаж (свойство) Copy, таких как i32, зн-ия копируются внутрь
    // хэш-отображения. Для обладаемых значений, таких как String, значения будут перемещены
    let field_name = String::from("Любимый цвет");
    let field_value = String::from("Blue");

    let mut map = HashMap::new();
    map.insert(field_name, field_value);
    // Так как String не реализует типаж Copy (не имеет такого свойства) (в отличие от срезов),
    // то эти значения, переданные по аргументам ф-ии insert, будут перемещены.
    // Но если мы вставим ссылки, то значения не будут перемещены, однако эти значения,
    // на которые указывают ссылки должны быть действительны по крайней мере до тех пор, пока
    // действует хэш-отображение.

    // Доступ к значениям в хэше:
    let team_name = String::from("Blue");
    // результат выполнения будет равен Some(&10). То есть целевой результат будет обёрнут
    // в Some, потому что метод get возвращает Option<&V>. Если же ключа в хэш-отображении нет, то
    // метод get вернёт None.
    let score = scores.get(&team_name);    
    match score {
        None => println!("There is no available key {team_name} !"),
        Some(s) => println!("Scores of {team_name} is {s}"),
    }

    // перебор мапы через for (если не указать знак ссылки, то 
    // scores "переместится" в цикл, так как HashMap не реализует типаж Copy):
    for (key, value) in &scores {
        println!("{}: {}", key, value);
    }

    let mut scores = HashMap::new();
    // обновление через insert
    scores.insert(&team_name, 10);
    scores.insert(&team_name, 30);
    let score = scores.get(&team_name);    
    match score {
        None => println!("There is no available key {team_name} !"),
        Some(s) => println!("Scores of {team_name} is {s} now !!"),
    }
    // вывод для отладки:
    println!("{scores:?}");

    let mut scores = HashMap::new();
    // для перезаписи только в том случае, когда КЛЮЧ ПРИСУТСТВУЕТ БЕЗ ЗНАЧЕНИЯ
    scores.insert(String::from("Blue"), 10);
    // Метод entry создаст пару: ("Yellow":None), а вызов `or_insert` добавит
    // значение для этого ключа, если зн-ия ещё нет (оно None).
    scores.entry(String::from("Yellow")).or_insert(10);
    println!("{scores:?}");

    // Обновление предыдущего значения ключа:
    let text = "hello world wonderful world";
    let mut map = HashMap::new();
    // split_whitespace возвращает итератор на фрагменты (subslices) текста
    for word in text.split_whitespace() {
        // та же логика, что и выше, но с увеличением значения по ссылке,
        // т.к. or_insert возвращает mutable ссылку на вставленное значение по ключу (&mut v).
        let count = map.entry(word).or_insert(0);
        *count += 1;
    }

    println!("{map:?}"); 

}
