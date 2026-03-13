<?php
    $cmd = "ls -la";
    // удаляем символы, позволяющие выполнить несколько команд
    exec(escapeshellcmd($cmd), $output, $status);
    if ($status) {
        printf("Failed to execute $cmd: %s\n", $output);
    } else {
        echo "<pre>";
        printf("Command '%s' successfully executed\n", $cmd);
        // Неверно - не получится вывести нормально без превращения специальных символов в символы, читаемые html.
        // printf("Output: %s\n", $output);
        // Верно - htmlspecialchars превращает любые специальные символы, возвращаемые системой,
        // в символы, которые могут быть восприняты и правильно отображены, как код HTML.
        foreach($output as $line)
            echo htmlspecialchars("$line\n");
    }
?>