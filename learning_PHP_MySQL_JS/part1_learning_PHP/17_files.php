<?php
    echo "<pre>";

    $filename = "17_test_file.txt";

    if (file_exists($filename)) {
        printf("File %s exists !\n\n", $filename);
    } else {
        printf("File %s doesn't exists, creating..\n", $filename);
        
        $fh = fopen($filename, 'w') or die("Failed to create new file");
        $text = <<<_END
        String 1
        String 2
        String 3\n
        _END;

        // при выполнении die открытый файл закрывается автоматически.
        fwrite($fh, $text) or die("Failed to write into file");
        fclose($fh);
        
        printf("File %s successfully created and data writed !\n\n", $filename);
    }

    printf("Trying to read ONE LINE from file..\n");
    $fh = fopen($filename, 'r') or die("File doesn't exists or you rights not corresponds");
    $line = fgets($fh);
    fclose($fh);
    printf("%s\n\n", $line);

    printf("Trying to read 10 bytes of data from file..\n");
    $fh = fopen($filename, 'r') or die("File doesn't exists or you rights not corresponds");
    $line = fread($fh, 10);
    fclose($fh);
    printf("%s\n\n", $line);

    printf("Trying to copy file..\n");
    $backup = "$filename" . ".bak";
    copy($filename, $backup) or die("Failed to copy: check existance of file or rights");
    // альтернативный вариант:
    // if (!copy($filename, $backup))
    //     printf("Failed to copy");
    printf("File %s successfully copied in name %s !\n\n", $filename, $backup);

    printf("Trying to remove file !\n");
    if (!unlink($backup))
        printf("Failed to remove file %s\n", $backup);

    printf("File %s successfully removed !\n\n", $backup);

    printf("Trying to update file $filename\n");
    $fh = fopen($filename, 'r+') or die("Failed to open $filename !");
    $text = fgets($fh);
    fseek($fh, 0, SEEK_END);
    fwrite($fh, "\n$text") or die("Failed to write into file $filename !");
    fclose($fh);
    printf("File %s successfully updated !\n\n", $filename);

    printf("Trying to read full file $filename !\n");
    $fh = fopen($filename, 'r') or die("Failed to open $filename for reading !");
    for ($i = 0; $text = fgets($fh); $i++) {
        printf("%d: %s", $i, $text);
    }
    fclose($fh);
    // можно сделать проще и использовать функцию file_get_contents("$filename");
    printf("File full-readed successfully !\n\n");

    // Обновление файла с использованием блокировки. Может понадобится, когда файлом
    // пользуется более одного пользователя.
    printf("Trying to update file $filename with locking !\n");
    $fh = fopen($filename, 'r+') or die("Failed to open file");
    $text = fgets($fh);

    if (flock($fh, LOCK_EX)) {
        fseek($fh, 0, SEEK_END);
        // die автоматически закрывает файловый дескриптор и снимает блокировку.
        fwrite($fh, "$text") or die("Failed to open the file $filename");
        flock($fh, LOCK_UN);
    } else {
        printf("File %filename is locked already !\n");
    }
    fclose($fh);
    printf("File $filename updated with locking successfully !\n\n");

    echo "</pre>";
?>