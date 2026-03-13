1. Running for sql commands execution: `mysql -u root -p`
2. If it's your first running, you can use empty password (just press Enter)
3. After '2', in mysql cmd-line: `CREATE USER '<user>'@'<hostname>' IDENTIFIED BY '<password>'; GRANT PRIVILEGES ON *.* TO '<user>'@'<hostname>'`
    execute it with field `<>` filling.
4. Exit and re-run first command with '<user>', for example: `mysql -u k1r4 -p`.