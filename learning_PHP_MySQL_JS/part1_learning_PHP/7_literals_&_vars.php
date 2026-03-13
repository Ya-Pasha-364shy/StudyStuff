<?php
    $myname = "Pavel";
    $myage = 25;

    echo "a: " . 73      . "<br>"; // Числовой литерал
    echo "b: " . "Hello" . "<br>"; // Строковый литерал
    echo "c: " . FALSE   . "<br>"; // Литерал константы (в результате тут будет пустота)
    echo "d: " . $myname . "<br>"; // Строковая переменная
    echo "e: " . $myage  . "<br>"; // Числовая переменная

    $day_number = 1;
    $days_to_new_year = 366 - $day_number;

    function check_new_year() {
        global $days_to_new_year;
        if ($days_to_new_year < 30) {
            echo "Скоро новый год !";
        }
    } 
    check_new_year();
?>