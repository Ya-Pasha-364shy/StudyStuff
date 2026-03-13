-- first, create a new table and fill ddata into it
CREATE TABLE customers(
    name VARCHAR(128),
    isbn CHAR(13),
    PRIMARY KEY(isbn));

INSERT INTO customers(name, isbn) VALUES
    ('Joe Bloggs', '9780099533474'),
    ('Mary Smith', '9780582506206'),
    ('Jack Wilson', '9780517123201');

SELECT * FROM customers;

-- Joinable SELECT-query 
SELECT name, author, title FROM customers,classics WHERE
    customers.isbn=classics.isbn;

-- When NATURAL JOIN using, you can make it easier
SELECT name, author, title FROM customers NATURAL JOIN classics;
-- is equivalent to command above
SELECT name, author, title FROM classics NATURAL JOIN customers;

-- If need to specify column name, you can use JOIN...ON to get same result
SELECT name, author, title FROM customers JOIN classics ON customers.isbn=classics.isbn;

-- using AS keyword for alias (pseudonyms) creations
SELECT name,author,title FROM customers AS cust, classics AS class WHERE
    cust.isbn=class.isbn;