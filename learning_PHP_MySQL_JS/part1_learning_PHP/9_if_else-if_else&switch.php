<?php
    $bank_balance = 1000;
    if ($bank_balance < 100) {
        $money = 1000;
        $bank_balance += $money;
    } else if ($bank_balance > 200) {
        $savings += 100;
        $bank_balance -= 100;
    } else {
        $savings += 50;
        $bank_balance -= 50;
    }
    echo "Savings: $savings";
    echo "<br>";
    echo "Bank balance: $bank_balance";
    echo "<br>";
    echo "money: $money";
    echo "<br>";

    $page = "Qwerty";
    switch ($page)
    {
        case "Home":
            echo "Home page selected";
            break;
        case "About":
            echo "About page selected";
            break;
        case "News":
            echo "News page selected";
            break;
        case "Login":
            echo "Login page selected";
            break;
        default:
            echo "Unknown page selected: $page";
            break;
    }
    echo "<br>";
?>