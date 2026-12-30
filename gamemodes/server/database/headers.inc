#if defined _MODULE_DATABASE_HEADERS
	#endinput
#endif
#define _MODULE_DATABASE_HEADERS

#define DB_CONFIG_FILE		"mysql.ini"
#define DB_CHARSET			"utf8mb4"
#define DB_QUERY_SIZE		(512)

new MySQL:g_hMySQL = MYSQL_INVALID_HANDLE;

new const g_rgszDbSchema[][] =
{
	"CREATE TABLE IF NOT EXISTS `accounts` (" \
		"`id` INT UNSIGNED NOT NULL AUTO_INCREMENT," \
		"`username` VARCHAR(24) NOT NULL," \
		"`email` VARCHAR(64) NOT NULL," \
		"`password` CHAR(64) NOT NULL," \
		"`salt` CHAR(16) NOT NULL," \
		"`admin_level` TINYINT UNSIGNED NOT NULL DEFAULT 0," \
		"`banned` TINYINT(1) NOT NULL DEFAULT 0," \
		"`register_ip` VARCHAR(45) NOT NULL," \
		"`last_ip` VARCHAR(45) NOT NULL," \
		"`created_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP," \
		"`last_login` TIMESTAMP NULL DEFAULT NULL," \
		"PRIMARY KEY (`id`)," \
		"UNIQUE KEY `uq_username` (`username`)," \
		"UNIQUE KEY `uq_email` (`email`)" \
	") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4",

	"CREATE TABLE IF NOT EXISTS `characters` (" \
		"`id` INT UNSIGNED NOT NULL AUTO_INCREMENT," \
		"`account_id` INT UNSIGNED NOT NULL," \
		"`slot` TINYINT UNSIGNED NOT NULL," \
		"`name` VARCHAR(24) NOT NULL," \
		"`gender` TINYINT UNSIGNED NOT NULL DEFAULT 0," \
		"`skin` SMALLINT UNSIGNED NOT NULL DEFAULT 0," \
		"`money` INT NOT NULL DEFAULT 0," \
		"`bank` INT NOT NULL DEFAULT 0," \
		"`health` FLOAT NOT NULL DEFAULT 100," \
		"`armour` FLOAT NOT NULL DEFAULT 0," \
		"`pos_x` FLOAT NOT NULL DEFAULT 0," \
		"`pos_y` FLOAT NOT NULL DEFAULT 0," \
		"`pos_z` FLOAT NOT NULL DEFAULT 0," \
		"`angle` FLOAT NOT NULL DEFAULT 0," \
		"`interior` SMALLINT UNSIGNED NOT NULL DEFAULT 0," \
		"`world` INT UNSIGNED NOT NULL DEFAULT 0," \
		"`created_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP," \
		"`last_played` TIMESTAMP NULL DEFAULT NULL," \
		"PRIMARY KEY (`id`)," \
		"UNIQUE KEY `uq_account_slot` (`account_id`, `slot`)," \
		"UNIQUE KEY `uq_name` (`name`)," \
		"CONSTRAINT `fk_characters_account` FOREIGN KEY (`account_id`) REFERENCES `accounts` (`id`) ON DELETE CASCADE" \
	") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4"
};
