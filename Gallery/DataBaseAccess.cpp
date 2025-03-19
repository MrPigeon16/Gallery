#include "IDataAccess.h"
#include "DataBaseAccess.h"

// need to delet SQLITE_SEQUENCE becuase I have an auto increasemet coullom

bool DataBaseAccess::open()
{
	
	int doesFileExist = _access(DB_NAME, 0);
	
	int result = sqlite3_open(DB_NAME, &this->_db);
	//make sure it's open
	if (result != SQLITE_OK) {
		this->_db = nullptr;
		return false;
	}
	//creat if doesnt exits
	if (doesFileExist != 0)
	{
        std::string createTablesSQL =
            "CREATE TABLE IF NOT EXISTS USERS ("
            "  ID INTEGER PRIMARY KEY AUTOINCREMENT, "
            "  NAME TEXT NOT NULL"
            ");"
            "CREATE TABLE IF NOT EXISTS ALBUMS ("
            "  ID INTEGER PRIMARY KEY AUTOINCREMENT, "
            "  NAME TEXT NOT NULL, "
            "  CREATION_DATE TEXT NOT NULL, "
            "  USER_ID INTEGER, "
            "  FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE"
            ");"
            "CREATE TABLE IF NOT EXISTS PICTURES ("
            "  ID INTEGER PRIMARY KEY AUTOINCREMENT, "
            "  NAME TEXT NOT NULL, "
            "  LOCATION TEXT NOT NULL, "
            "  CREATION_DATE TEXT NOT NULL, "
            "  ALBUM_ID INTEGER, "
            "  FOREIGN KEY(ALBUM_ID) REFERENCES ALBUMS(ID) ON DELETE CASCADE"
            ");"
            "CREATE TABLE IF NOT EXISTS TAGS ("
            "  ID INTEGER PRIMARY KEY AUTOINCREMENT, "
            "  PICTURE_ID INTEGER, "
            "  USER_ID INTEGER, "
            "  FOREIGN KEY(PICTURE_ID) REFERENCES PICTURES(ID) ON DELETE CASCADE, "
            "  FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE"
            ");";

        char* errMessage = nullptr;
        int result2 = sqlite3_exec(this->_db, createTablesSQL.c_str(), nullptr, nullptr, &errMessage);
        if (result2 != SQLITE_OK)
        {
            return false;
        }
        return true;    
	}
}

void DataBaseAccess::close()
{
    sqlite3_close(this->_db);
    this->_db = nullptr;
}

void DataBaseAccess::clear()
{
    this->_albums.clear();
    this->_users.clear();

    this->close();
    remove(DB_NAME);

    this->open();
}

void DataBaseAccess::closeAlbum(Album& pAlbum)
{
    delete &pAlbum;
}

void DataBaseAccess::deleteAlbum(const std::string& albumName, int userId)
{
    char* errMessage = nullptr;
    //the query :)
    std::string delAlbumQ = "DELETE FROM ALBUMS WHERE NAME = '" + albumName + "' AND USER_ID = '" + std::to_string(userId) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'ALBUMS';";
    sqlite3_exec(this->_db, delAlbumQ.c_str(), nullptr, nullptr, &errMessage);

}

void DataBaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    char* errMessage = nullptr;
    std::string tagUserQ = "INSERT INTO TAGS (PICTURE_ID, USER_ID) VALUES ((SELECT PICTURES.ID FROM PICTURES INNER JOIN ALBUMS ON PICTURES.ALBUM_ID = ALBUMS.ID WHERE PICTURES.NAME = \"" + pictureName + "\" AND ALBUMS.NAME = \"" + albumName + "\"), " + std::to_string(userId) + ");";
    sqlite3_exec(this->_db, tagUserQ.c_str(), nullptr, nullptr, &errMessage);
}

void DataBaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    char* errMessage = nullptr;
    std::string unTagPicQ = "DELETE FROM TAGS WHERE PICTURE_ID=(SELECT ID FROM PICTURES WHERE ALBUM_ID=(SELECT ID FROM ALBUMS WHERE NAME= '" + albumName + "') AND NAME = '" + pictureName + "' ) AND USER_ID = '" + std::to_string(userId) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'TAGS';";
    sqlite3_exec(this->_db, unTagPicQ.c_str(), nullptr, nullptr, &errMessage);
}

void DataBaseAccess::createUser(User& user)
{
    char* errMessage = nullptr;
    std::string createUSerQ = "INSERT INTO USERS (ID,NAME) VALUES ('" + std::to_string(user.getId()) + ", " + user.getName() + "');";
    sqlite3_exec(this->_db, createUSerQ.c_str(), nullptr, nullptr, &errMessage);
}

void DataBaseAccess::deleteUser(const User& user)
{
    char* errMessage = nullptr;
    std::string deleteUserQ = "DELETE FROM USERS WHERE ID= '" + std::to_string(user.getId()) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'USERS';";
    sqlite3_exec(this->_db, deleteUserQ.c_str(), nullptr, nullptr, &errMessage);
}


