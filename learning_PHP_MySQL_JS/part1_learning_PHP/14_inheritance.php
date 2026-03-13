<?php
    class User
    {
        function __construct($param1, $param2) {
            $this->username = $param1;
            $this->password = $param2;
            
            echo "object with name: $param1 constructed successfully<br>";
        }

        function __destruct() {
            echo "object with name: $this->username destructed successfully<br>";
        }

        public function print_capabilities() {
            echo("Username = " . $this->username . "<br>");
            echo("Password = " . $this->password . "<br>");
        }

        public function get_sp() {
            return self::$static_p;
        }

        // если здесь заменить public на final, то будет ошибка в дочернем классе, потому что
        // этот квалификатор навешивает запрет на переопределение этот метода в дочерних классах.
        public function test() {
            echo "Hello from parent class - \"User\" !<br>";
        }

        public function test_wrap() {
            self::test();
        }
        static $static_p = "static property of the class User";
        public $username, $password;
    }

    class Subscriber extends User {
        function __construct($name, $pass, $phone, $email) {
            parent::__construct($name, $pass);

            $this->phone = $phone;
            $this->email = $email;
        }

        function display() {
            echo "Name: " . $this->username . "<br>";
            echo "Pass: " . $this->password . "<br>";
            echo "Phone: ". $this->phone    . "<br>";
            echo "Email: ". $this->email    . "<br>";
        }

        public function test() {
            echo "Hello from child class - \"Subscriber\" !<br>";
        }

        public function test_wrap() {
            self::test();
        }

        public $phone, $email;
    }

    $pablo = new Subscriber("Pablo Black", "qwe123", "+79998765432", "pablo@black.com");
    $pavel = new User("Pavel Chernov", "qwerty1235");

    $pablo->display();
    $pablo->print_capabilities();
    $pavel->print_capabilities();

    $pablo->test_wrap();
    $pavel->test_wrap();
?>