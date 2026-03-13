CREATE TABLE accounts (
    number INT,
    balance FLOAT,
    PRIMARY KEY(number)
) ENGINE InnoDB;

INSERT INTO accounts(number, balance) VALUES
    (12345, 1025.50),
    (67890, 140.00);

SELECT * FROM accounts;

-- simple transaction examples here

BEGIN;
UPDATE accounts SET balance=balance+25.11 WHERE number=12345;
COMMIT;

SELECT * FROM accounts;

-- ROLLBACK command
-- ROLLBACK just forget all commands, that was before it;

BEGIN;
UPDATE accounts SET balance=balance-250 WHERE number=12345;
UPDATE accounts SET balance=balance+250 WHERE number=67890;
SELECT * FROM accounts;
-- +--------+---------+
-- | number | balance |
-- +--------+---------+
-- |  12345 |  800.61 |
-- |  67890 |     390 |
-- +--------+---------+

ROLLBACK;
SELECT * FROM accounts;
-- +--------+---------+
-- | number | balance |
-- +--------+---------+
-- |  12345 | 1050.61 |
-- |  67890 |     140 |
-- +--------+---------+

-- EXPLAIN command

EXPLAIN SELECT * FROM accounts WHERE number=12345;
-- +----+-------------+----------+------------+-------+---------------+---------+---------+-------+------+----------+-------+
-- | id | select_type | table    | partitions | type  | possible_keys | key     | key_len | ref   | rows | filtered | Extra |
-- +----+-------------+----------+------------+-------+---------------+---------+---------+-------+------+----------+-------+
-- |  1 | SIMPLE      | accounts | NULL       | const | PRIMARY       | PRIMARY | 4       | const |    1 |   100.00 | NULL  |
-- +----+-------------+----------+------------+-------+---------------+---------+---------+-------+------+----------+-------+

DROP TABLE accounts;