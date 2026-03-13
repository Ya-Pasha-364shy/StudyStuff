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

        static $static_p = "static property of the class User";
        public $username, $password;
    }

    $pavel = new User("Pavel Chernov", "qwerty123");

    $alex =  clone $pavel;
    $alex->username = "Alex";
    $alex->password = "1234567890";

    $pavel->print_capabilities();
    $alex->print_capabilities();

    echo "[1] Test static property: " . User::$static_p . "<br>";
    echo "[2] Test static property: " . $pavel->get_sp() . "<br>";
    echo "[3] Test static property: " . $pavel->static_p . "<br>"; // error

?>