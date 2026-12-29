# Install the MariaDB Server  

The SQL scripts creating the database and the tables provided use language specific to the MariaDB server, MySQL will not work.  

**bash**  

```
sudo apt update && sudo apt upgrade -y
sudo apt install -y mariadb-server
```

# Start, Enable, and Check Status  

The service usually starts automatically, though it's worth verifying:

**bash**  

```
sudo systemctl start mariadb
sudo systemctl enable mariadb
sudo systemctl status mariadb
```

# Secure the Installation  

Run the interactive hardening script and answer y to the prompts (set a root password if needed, remove anonymous users, disallow remote root login, drop the test database, and reload privileges):

**bash**  

```
sudo mariadb-secure-installation
```

# Create a Database and User  

Open the MariaDB shell and create a dedicated account instead of using root for apps:

```
sudo mariadb
```

**SQL**  

```sql
CREATE DATABASE production_ptsdb;
CREATE USER 'YOURDATABASEUSERNAME'@'localhost' IDENTIFIED BY 'STRONGPASSWORD';
GRANT ALL PRIVILEGES ON app_db.* TO 'app_user'@'localhost';
FLUSH PRIVILEGES;
EXIT;
```

# Using the application:  

If you are planning to use the application after running the build and tests you need to add the tables to the production database:

**bash**  

```
mariadb -u YOURDATABASEUSERNAME -pSTRONGPASSWORD << libdbmodels/sqlscripts/production_ptsdb.sql  
```

## Add a user to the database  

**bash**  

```
mariadb -u YOURDATABASEUSERNAME -pSTRONGPASSWORD
```

In the INSERT statement below replace the YOUR values with the proper values, replace 'M' with your middle initial.  

**SQL**  

```
INSERT INTO user_profile(id_organization, last_name, first_name, middle_initial, email_address, user_login, hashed_password, preferences, last_modified_by_user ) VALUES (NULL, 'YOURlASTNAME', 'YOURFIRSTNAME', 'M', 'YOUREMAIL@YOUREMAINDOMAIN.DOM', 'YOURLOGINNAME', 'YOURPASSWORD', '6:30 AM;5:00 PM;0;0;0;0', 1 );
EXIT
```

