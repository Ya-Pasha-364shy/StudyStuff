-- simple table creation

CREATE TABLE classics (
    author VARCHAR(128),
    title VARCHAR(128),
    type VARCHAR(128),
    year CHAR(4)
) ENGINE InnoDB; -- it's engine uses by default in MySQL/MariaDB
