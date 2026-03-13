<?php
    $count += 2;
    echo $count; // 2
    echo ++$count;
    echo $count++;
    echo "<br>";

    $str = "Hello";
    $str .= ", World !";
    echo $str;
    echo "<br>";

    $author = "Brian W. Kernighan";
    echo <<<_END
    Debugging is twice as hard as writing the code in the first place.

    Therefore, if you write the codee as cleverly as possible, you are,

     by definition, not smart to debug it.

    $author.
    _END;
    // можно также присвоить многострочный текст имени переменной используя = после имени переменной.

    echo $count;
?>