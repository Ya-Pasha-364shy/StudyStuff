<?php
    $came_from = $_SERVER['HTTP_REFERRER']; // не безопасно
    echo $came_from;
    echo "<br>";
    // безопасно, потому что преобразует символы в элементы HTML.
    $came_from_safety = htmlentities($_SERVER['HTTP_REFERER']);
    echo $came_from_safety;
    echo "<br>";
?>