<?php
    $empty_obj = new User;
    print_r($empty_obj); echo "<br>";

    class User {
        public $name, $password;

        function save_user() {
            echo "some code here, that save user into some storage";
            echo "<br>";
        }
    }
    $obj = new User;
    $obj->name = "Pavel";
    $obj->password = "password";
    $obj->save_user();

    // копирование объекта приводит к копированию ссылки на объект.
    $empty_obj = $obj;
    $empty_obj->name = "Alex";

    print_r($obj); echo "<br>";
    print_r($empty_obj); echo "<br>";
    /**
     * Вывод:
     * User Object ( [name] => [password] => )
     * some code here, that save user into some storage
     * User Object ( [name] => Alex [password] => password )
     * User Object ( [name] => Alex [password] => password ) 
     */

    // для того, чтобы создать именно новый объект, а не ссылку на старый,
    // необходимо использовать встроенную функцию clone();

    $pavel_obj = clone $obj;
    $pavel_obj->name = "Pavel Chernov";

    print_r($obj); echo "<br>";
    print_r($pavel_obj); echo "<br>";
?>