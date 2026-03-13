use std::io;
use rand::Rng;
use std::cmp::Ordering;

// fn main() {
//     println!("Guess the number !");

//     let mut guess = String::new();
//     let mut rng = rand::thread_rng();
//     let secret_number: u32 = rng.gen_range(1, 101);
//     println!("Secret number equals {}", secret_number);

//     println!("Please, enter your guessing: ");
//     io::stdin().read_line(&mut guess).expect("Cannot read string\n");
//     let guess: u32 = guess.trim().parse().expect("Please, enter the number !\n");
//     println!("Your number is: \"{}\"", guess);

//     match guess.cmp(&secret_number) {
//         std::cmp::Ordering::Less => println!("Too small !"),
//         std::cmp::Ordering::Equal => println!("You won !"),
//         std::cmp::Ordering::Greater => println!("Too big !"),
//     }
// }

fn main() {
    println!("Guess the number !");
    let secret_number: u32 = rand::thread_rng().gen_range(1, 101);

    loop {
        // если здесь вынести guess за цикл, то он на каждой итерации будет ловить ошибку.
        let mut guess = String::new();

        println!("Please, enter your guessing: ");
        io::stdin().read_line(&mut guess).expect("Cannot read string\n");
        let guess: u32 = match guess.trim().parse() {
            Ok(num) => num,
            Err(_) => continue,
        };
        println!("Your number is: {}", guess);

        match guess.cmp(&secret_number) {
            Ordering::Less => println!("Too small !"),
            Ordering::Greater => println!("Too big !"),           
            Ordering::Equal => {
                println!("You won !");
                break;
            }
        }
    }
}