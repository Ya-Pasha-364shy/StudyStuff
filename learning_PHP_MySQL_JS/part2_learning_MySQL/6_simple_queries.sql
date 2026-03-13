-- select all data from all rows in classics table
SELECT * FROM classics;
-- select all data from author and title columns from classics table
SELECT author, title FROM classics;
-- get count of rows in full table
SELECT COUNT(*) FROM classics;
-- select all authors from classics exclude duplicates of author

-- add another book of Charles Dickens
INSERT INTO classics(author, title, category, year, isbn)
    VALUES('Charles Dickens', 'Little Dorrit', 'Fiction', '1857', '9780141439969');

SELECT author FROM classics;
SELECT DISTINCT author FROM classics;

-- Filtering output by WHERE:
SELECT author, title FROM classics WHERE author="Mark Twain";

-- When removing a row, use DELETE
DELETE FROM classics WHERE title='Little Dorrit';

-- Simple regular expression by LIKE
SELECT author, title FROM classics WHERE author LIKE "Charles%";
SELECT author, title FROM classics WHERE title LIKE "%Species";
SELECT author, title FROM classics WHERE title LIKE "%and%";
-- Also, we can use LIKE with logic binary operators: AND, OR, NOT:
SELECT author, title FROM classics WHERE author LIKE "Charles%" AND author NOT LIKE "%Darwin";

-- When need specify number of rows in output use LIMIT (Remember, that counting starts with ZERO):
SELECT author, title FROM classics LIMIT 3;
SELECT author, title FROM classics LIMIT 1,2;
SELECT author, title FROM classics LIMIT 3,1;

-- select by several fields, that uses to FULLTEXT index:
SELECT author, title FROM classics WHERE MATCH(author, title) AGAINST('and');
SELECT author, title FROM classics WHERE MATCH(author, title) AGAINST('curiosity shop');
SELECT author, title FROM classics WHERE MATCH(author, title) AGAINST('tom sawyer');

-- match...against in boolean mode:
-- "+" means that need to return all rows, that contains this word,
-- "-" means that need to exclude this word from search.
SELECT author, title FROM classics WHERE MATCH(author, title) AGAINST('+charles -species' IN BOOLEAN MODE);

-- For updating one or more records by filter, use UPDATE...SET:
UPDATE classics SET author='Mark Twain (Samuel Langhorne Clemens)' WHERE author='Mark Twain';
UPDATE classics SET category='Classic Fiction' WHERE category='Fiction';
-- +---------------------------------------+-----------------------------+-----------------+------+---------------+
-- | author                                | title                       | category        | year | isbn          |
-- +---------------------------------------+-----------------------------+-----------------+------+---------------+
-- | Charles Dickens                       | The Old Curiosity Shop      | Classic Fiction | 1841 | 9780099533474 |
-- | William Shakespeare                   | Romeo and Juliet            | Play            | 1594 | 9780192814968 |
-- | Charles Darwin                        | The Origin of Species       | NonFiction      | 1856 | 9780517123201 |
-- | Jane Austen                           | Pride and Prejudice         | Classic Fiction | 1811 | 9780582506206 |
-- | Mark Twain (Samuel Langhorne Clemens) | The adventure of Tom Sawyer | Classic Fiction | 1876 | 9781598184891 |
-- +---------------------------------------+-----------------------------+-----------------+------+---------------+

-- For output of SELECT-query in ORDER, use ORDER (ascending order by default, and with possibility use descending order - by DESC keyword):
SELECT author, title FROM classics ORDER BY author;
-- +---------------------------------------+-----------------------------+
-- | author                                | title                       |
-- +---------------------------------------+-----------------------------+
-- | Charles Darwin                        | The Origin of Species       |
-- | Charles Dickens                       | The Old Curiosity Shop      |
-- | Jane Austen                           | Pride and Prejudice         |
-- | Mark Twain (Samuel Langhorne Clemens) | The adventure of Tom Sawyer |
-- | William Shakespeare                   | Romeo and Juliet            |
-- +---------------------------------------+-----------------------------+

SELECT author, title FROM classics ORDER BY title DESC;
-- +---------------------------------------+-----------------------------+
-- | author                                | title                       |
-- +---------------------------------------+-----------------------------+
-- | Charles Darwin                        | The Origin of Species       |
-- | Charles Dickens                       | The Old Curiosity Shop      |
-- | Mark Twain (Samuel Langhorne Clemens) | The adventure of Tom Sawyer |
-- | William Shakespeare                   | Romeo and Juliet            |
-- | Jane Austen                           | Pride and Prejudice         |
-- +---------------------------------------+-----------------------------+

-- When need to GROUP output of SELECT-query by some field, use GROUP BY.
-- So, if u need to get integer information about some column, use this: 
SELECT category, COUNT(author) FROM classics GROUP BY category;
-- +-----------------+---------------+
-- | category        | COUNT(author) |
-- +-----------------+---------------+
-- | Classic Fiction |             3 |
-- | Play            |             1 |
-- | NonFiction      |             1 |
-- +-----------------+---------------+

