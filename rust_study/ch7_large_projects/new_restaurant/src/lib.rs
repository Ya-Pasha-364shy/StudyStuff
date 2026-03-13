// эта запись сообщает компилятору, что нужно загрузить содержимое модуля
// из другого файла, но с тем же именем, что и модуль (front_of_house)
mod front_of_house;

pub use crate::front_of_house::hosting;

// дерево модулей:
// mod front_of_house {
//     mod hosting {
//         fn add_to_waitlist() {}
//     }
// }

pub fn eat_at_restaurant() {
    hosting::add_to_waitlist();
}