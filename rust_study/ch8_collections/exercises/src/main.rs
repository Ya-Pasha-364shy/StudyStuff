use std::io;
use std::collections::HashMap;

// a) Given a list of integers, use vector and return the median and mode 
fn taska() -> (i32, i32)  {
    let mid: i32;
    let mut mode: i32 = 0;

    let mut n = String::new();
    println!("Enter N: ");
    io::stdin().read_line(&mut n).expect("Cannot read N\n");
    let mut n: usize = match n.trim().parse() {
        Ok(num) => num,
        Err(_) => {
            println!("Invalid value of N !");
            return (-1, -1);
        }
    };

    println!("Seq of N nums (' ' is delim): ");
    let mut v = String::new();
    io::stdin().read_line(&mut v).expect("Cannot read a line\n");
    let v_str: Vec<&str> = v.splitn(n, char::is_whitespace).collect();
    if v_str.is_empty() {
        return (-1, -1);
    }
    let sz = v_str.len();
    if sz < n {
        n = sz ;
    }
    println!("v_str = {v_str:?} ; len = {sz}");

    let mut v: Vec<i32> = Vec::new(); 
    for i in 0..n {
        let token: &str = v_str[i];
        match token.trim().parse() {
            Ok(num) => {
                v.push(num);
            },
            Err(_) => continue,
        };
    }

    v.sort();
    mid = v[n / 2];

    let mut map = HashMap::new();
    let mut max = 0;

    for num in v {
        let count = map.entry(num).or_insert(0);
        *count += 1;
        if *count > max {
            max = *count;
            mode = num;
        }
    }

    (mid, mode)
}

// b) Convert strings to Pig-latin
fn taskb() -> String {
    let mut res = String::new();
    let consonants = ['b', 'c', 'd', 'f', 'g', 'h', 'k', 'l', 'm', 'n', 'p',
                      'q', 'r', 's', 't', 'v', 'w', 'x', 'z'];

    println!("Enter your sequence: ");
    let mut seq = String::new();
    io::stdin().read_line(&mut seq).expect("Cannot read a line\n");
    let seq_v: Vec<&str> = seq.split_ascii_whitespace().collect();

    for item in &seq_v {
        let mut it : String = item.to_lowercase();
        if it.starts_with(consonants) {
            let after_it = it.split_off(1);
            res = res + &(format!("{}-{} ", after_it, it + "ay"));
        } else {
            res = res + &(format!("{}-{} ", it, "hay"));
        }
    }

    res
}

// c) create a text interface to allow a user to add employee names to a department in a company;
// for example, “Add Sally to Engineering” or “Add Amir to Sales.”
// Then, let the user retrieve a list of all people in a department
// or all people in the company by department, sorted alphabetically.
fn taskc() {
    let mut map: HashMap<String, Vec<String>> = HashMap::new();
    let mut choise: usize;
    let mut line = String::new();

    loop {
        line.clear();
    
        println!("Menu:");
        println!("1. Add employee to department");
        println!("2. Print employees of department");
        println!("Other - Exit");

        match io::stdin().read_line(&mut line) {
            Err(error) => {
                println!("Cannot read the option: {error}");
                continue;
            },
            Ok(sz) => sz,
        };
        choise = match line.trim().parse() {
            Err(error) => {
                println!("Failed to convert line to choise: {error}");
                continue;
            }
            Ok(sz) => sz,
        };

        line.clear();
        if choise == 1 {
            println!("Enter a record in format: \"Add Sally to Engineering\"");
            match io::stdin().read_line(&mut line) {
                Err(error) => {
                    println!("Failed to read a record: {error}");
                    continue;
                }
                Ok(sz) => sz,
            };
            let tokens: Vec<&str> = line.split_ascii_whitespace().collect();
            if tokens.is_empty() {
                println!("Failed to split line by ASCII whitespaces");
                continue;
            }
            
            let department = tokens[tokens.len() - 1];
            let name = tokens[1];

            let value = map.entry(department.to_string()).or_insert(vec![]);
            value.push(name.to_string());
            value.sort();

        } else if choise == 2 {

            println!("Enter department name: ");
            match io::stdin().read_line(&mut line) {
                Err(error) => {
                    println!("Failed to read a record: {error}");
                    continue;
                }
                Ok(sz) => sz,
            };
            let department = line.trim();
            let vec = map.get(department);

            if let None = vec {
                println!("No such department name");
                continue;
            }
            let vec = vec.unwrap();

            let mut cnt = 1;
            println!("=======");
            for name in vec {
                println!("#{cnt}. {name}");
                cnt += 1;
            }
            println!("=======");
        } else {
            println!("Exit !");
            break;
        }
    }
}

fn main() {
    // println!("Task A: Middle and Mode of entered array: ");
    // let (mid, mode) = taska();
    // println!("Middle: {mid} ; Mode: {mode}");

    // println!("Task B: Convert a strings to \"Pig-latin\"");
    // let converted_sentense = taskb();
    // println!("Converted to: {converted_sentense}");

    println!("Task C: Text interface to allow users add employees to some department");
    taskc();
    println!("Done")
}