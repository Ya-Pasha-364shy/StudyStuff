<?php

    // цикл while
    $count = 1;
    while ($count++ <= 12)
        echo "[While][1] Число $count, уможенное на 12, равно " . $count * 12 . "<br>";

    // другая запись цикла while
    $count = 1;
    while ($count <= 12) {
        echo "[While][2] Число $count, уможенное на 12, равно " . $count * 12 . "<br>";
        ++$count;
    }

    // обратный цикл while, выполняющийся всегда хотя бы один раз
    $count = 1;
    do {
        echo "[While][3] Число $count, уможенное на 12, равно " . $count * 12 . "<br>";
        ++$count;
    } while ($count <= 12);

    // цикл for
    for ($count = 1; $count <= 12; ++$count)
        echo "[For][1] Число $count, уможенное на 12, равно " . $count * 12 . "<br>";

    
    // Прекращение работы цикла
    $fp = fopen("10_loop_generated_text.txt", 'wb');
    for ($i = 0; $i < 100; ++$i) {
        $written = fwrite($fp, "data");
        if ($written == false) break;
    }
    fclose($fp);

    // более короткая запись предыдущей конструкции
    $fp = fopen("10_loop_generated_text.txt", 'wb');
    for ($i = 0; $i < 100; ++$i)
        if (!fwrite($fp, "data")) break;

    fclose($fp);

    // перехват ошибки деления на 0 с помощью continue;
    $j = 11;
    while ($j-- > -10) {
        if ($j == 0) continue;
        echo (10 / $j) . "<br>";
    }

?>