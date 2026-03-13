<?php
    echo longdate(time());
    function longdate($timestamp) {
        return date("l F jS Y", $timestamp);
    }
    function test_static() {
        static $count = 0;
        echo $count;
        $count++;
        echo "<br>";
    }

    echo "<br>";
    echo test_static();
    echo test_static();
?>