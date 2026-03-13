-- Indexes are speed up searches of data by manipulating them in some way
-- Types of Indexes in MySQL: INDEX, PRIMARY KEY, FULLTEXT

ALTER TABLE classics ADD INDEX(author(20));
-- For example, when MySQL indexing title as shown below,
-- 'The Adventures of Tom Sawyer' will be saved in index by 'The Adventures of To'
ALTER TABLE classics ADD INDEX(title(20));
ALTER TABLE classics ADD INDEX(category(4));
ALTER TABLE classics ADD INDEX(year);

DESCRIBE classics;

-- equivalent command to commands above:
-- CREATE INDEX author ON classics(author(20));

-- we can create table with indexes at once:
-- CREATE TABLE classics (
--     author VARCHAR(128),
--     title VARCHAR(128),
--     category VARCHAR(128),
--     year CHAR(4),
--     INDEX(author(20)),
--     INDEX(title(20)),
--     INDEX(category(4)),
--     INDEX(year)) ENGINE InnoDB;

-- but it's not works, becouse PRIMARY KEY cannot be null when INSERT new field in alredy filled table
ALTER TABLE classics ADD isbn CHAR(13) PRIMARY KEY;

-- There are changes for create field with PRIMARY KEY index (It's good that we have a field with unique values)
ALTER TABLE classics ADD isbn CHAR(13);
UPDATE classics SET isbn='9781598184891' WHERE year='1876';
UPDATE classics SET isbn='9780582506206' WHERE year='1811';
UPDATE classics SET isbn='9780517123201' WHERE year='1856';
UPDATE classics SET isbn='9780099533474' WHERE year='1841';
UPDATE classics SET isbn='9780192814968' WHERE year='1594';
ALTER TABLE classics ADD PRIMARY KEY(isbn);

DESCRIBE classics;

-- For searching in pair of fields (columns), we can add a FULLTEXT index
ALTER TABLE classics ADD FULLTEXT(author,title);
