<?php
    // Работа с обычными массивами:

    // простое добавление элемента в массив, в конец
    $paper[] = "Copier";
    $paper[] = "Inkjet";

    // добавление по индексам
    $paper[2] = "A";
    $paper[3] = "AA";
    $paper[4] = "AAA";
    $paper[5] = "AAAA";

    // Обход массива через for:
    for ($j = 0; $j < 6; $j++) {
        echo "$j: $paper[$j]<br>";
    }

    $p1 = array("Copier", "Inkjet", "Laser", "Photo");
    echo "Элемент массива p1 по индексу 2: " . $p1[2] . "<br>";
    echo "Элемент массива p1 по индексу '3': " . $p1['3'] . "<br>";

    // Работа с ассоциативными массивами:
    $p2 = array('copier' => "Copier & Multipurpose",
                'inkjet' => "Inkjet Printer",
                'laser'  => "Laser Printer",
                'photo'  => "Photographic Paper");
    echo "Элемент массива p2 по ключу 'laser': " . $p2["laser"] . "<br>";

    $a['copier'] = "Copier & Multipurpose";
    $a['laser'] = "Laser Printer";
    $a['photo'] = "Photographic Paper";

    $i = 0;
    echo "printing array 'p2' by foreach-loop<br>";
    foreach ($p2 as $key => $value) {
        echo "$i: $key => $value<br>";
        ++$i;
    }

    $i = 0;
    echo "[1] printing array 'paper' by foreach-loop<br>";
    foreach ($paper as $item) {
        echo "$i: $item<br>";
        ++$i;
    }
    $i = 0;
    echo "[2] another printing array 'paper' by foreach-loop<br>";
    foreach ($paper as $key => $value) {
        echo "$key: $value<br>";
    }

    // Работа с многомерными массивами
    $products = array(
        'paper' => array(
            'copier' => "Copier & Multipurpose",
            'inkjet' => "Inkjet Printer",
            'laser'  => "Laser Printer",
            'photo'  => "Photographic Paper"          
        ),
        'pens' => array(
            'ball' => "Ball Point",
            'hilite' => "Highlighters",
            'marker' => "Markers"
        ),
        'misc' => array(
            'tape' => "Sticky Tape",
            'glue' => "Adhesives",
            'clips' => "Paperclips"
        ),
    );
    echo "<pre>";
    foreach ($products as $section => $item)
        foreach($item as $key => $value)
            echo "$section:\t$key\t($value)<br>";
    echo "</pre>";

?>