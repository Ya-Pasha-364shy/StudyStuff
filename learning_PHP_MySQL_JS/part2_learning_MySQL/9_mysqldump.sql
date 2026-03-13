-- Here is 'mysqldump' command exploration

-- With this command it possible to load databases or collections in one or several files.
-- that contains all instructions needable for backup all yours tables

-- You MAY to LOCK copied tables. For blocking reading of tables:
LOCK TABLES <table_name1> READ, <table_name2> READ ... 
-- For blocking on writing:
LOCK TABLES <table_name1> WRITE, <table_name2> WRITE ...

-- For UNLOCK blocking:
UNLOCK TABLES;

-- After that, you can use this command for backup creation:
```bash
$ mysqldump -u <user> -p<password> <database_name>
```

-- Possible output:
-- -- MySQL dump 10.13 
-- --
-- -- Host: localhost    Database: publications
-- -- ------------------------------------------------------
-- -- Server version	

-- /*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
-- /*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
-- /*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
-- /*!50503 SET NAMES utf8mb4 */;
-- /*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
-- /*!40103 SET TIME_ZONE='+00:00' */;
-- /*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
-- /*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
-- /*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
-- /*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

-- --
-- -- Table structure for table `classics`
-- --

-- DROP TABLE IF EXISTS `classics`;
-- /*!40101 SET @saved_cs_client     = @@character_set_client */;
-- /*!50503 SET character_set_client = utf8mb4 */;
-- CREATE TABLE `classics` (
--   `author` varchar(128) DEFAULT NULL,
--   `title` varchar(128) DEFAULT NULL,
--   `category` varchar(16) DEFAULT NULL,
--   `year` smallint DEFAULT NULL,
--   `isbn` char(13) NOT NULL,
--   PRIMARY KEY (`isbn`),
--   KEY `author` (`author`(20)),
--   KEY `title` (`title`(20)),
--   KEY `category` (`category`(4)),
--   KEY `year` (`year`),
--   FULLTEXT KEY `author_2` (`author`,`title`)
-- ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
-- /*!40101 SET character_set_client = @saved_cs_client */;

-- --
-- -- Dumping data for table `classics`
-- --

-- LOCK TABLES `classics` WRITE;
-- /*!40000 ALTER TABLE `classics` DISABLE KEYS */;
-- INSERT INTO `classics` VALUES ('Charles Dickens','The Old Curiosity Shop','Classic Fiction',1841,'9780099533474'),('William Shakespeare','Romeo and Juliet','Play',1594,'9780192814968'),('Charles Darwin','The Origin of Species','NonFiction',1856,'9780517123201'),('Jane Austen','Pride and Prejudice','Classic Fiction',1811,'9780582506206'),('Mark Twain (Samuel Langhorne Clemens)','The adventure of Tom Sawyer','Classic Fiction',1876,'9781598184891');
-- /*!40000 ALTER TABLE `classics` ENABLE KEYS */;
-- UNLOCK TABLES;

-- --
-- -- Table structure for table `customers`
-- --

-- DROP TABLE IF EXISTS `customers`;
-- /*!40101 SET @saved_cs_client     = @@character_set_client */;
-- /*!50503 SET character_set_client = utf8mb4 */;
-- CREATE TABLE `customers` (
--   `name` varchar(128) DEFAULT NULL,
--   `isbn` char(13) NOT NULL,
--   PRIMARY KEY (`isbn`)
-- ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
-- /*!40101 SET character_set_client = @saved_cs_client */;

-- --
-- -- Dumping data for table `customers`
-- --

-- LOCK TABLES `customers` WRITE;
-- /*!40000 ALTER TABLE `customers` DISABLE KEYS */;
-- INSERT INTO `customers` VALUES ('Joe Bloggs','9780099533474'),('Jack Wilson','9780517123201'),('Mary Smith','9780582506206');
-- /*!40000 ALTER TABLE `customers` ENABLE KEYS */;
-- UNLOCK TABLES;
-- /*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

-- /*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
-- /*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
-- /*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
-- /*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
-- /*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
-- /*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
-- /*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- -- Dump completed on 2026-01-09 19:57:42


-- For backup some table in specific database:
LOCK TABLES publications.classics READ;
`mysqldump -u <user> -p <database_name> <table> > <table>.sql`
UNLOCK TABLES;

-- All databases backup:
```bash
mysqldump -u user -p<password> --all-databases > all_databases.sql
```
-- Restore all backups at once:
`mysql -u user -p<password> < all_databases.sql`
-- Restore only needed databases:
`mysql -u user -p<password> -D <database_name> < <database_name>.sql`
-- Restore only needed table from specified database:
`mysql -u user -p<password> -D <database_name> < <table_name_from_specified_database>.sql`

