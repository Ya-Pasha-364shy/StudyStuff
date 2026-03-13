-- with ALTER TABLE we can do:
-- RENAME tables or fields,
-- MODIFY types of fields,
-- ADD new fields,
-- CHANGE name of fields with them types
-- DROP fields of table 

ALTER TABLE classics RENAME pre1900;
ALTER TABLE pre1900 RENAME classics;

ALTER TABLE classics MODIFY year SMALLINT;

ALTER TABLE classics ADD pages SMALLINT UNSIGNED;

DESCRIBE classics;

ALTER TABLE classics CHANGE type category VARCHAR(16);

-- search by pages is weird
ALTER TABLE classics DROP pages;