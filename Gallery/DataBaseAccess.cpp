#include "IDataAccess.h"
#include "DataBaseAccess.h"




bool DataBaseAccess::theEXEFunction(const std::string command)
{
    char* errMessage = nullptr;
    int res = sqlite3_exec(this->_db, command.c_str(), nullptr, nullptr, &errMessage);
    if (res != SQLITE_OK)
    {
        return false;
    }
    return true;
}

int callbackTags(void* _data, int argc, char** argv, char** azColName)
{
    auto& tagsList = *static_cast<std::list<int>*>(_data);

    for (int i = 0; i < argc; i++)
    {
        if (std::string(azColName[i]) == "USER_ID")
            tagsList.push_back(atoi(argv[i]));
    }

    return 0;
}

int callbackIntTypeFunction(void* data, int argc, char** argv, char** azColName)
{
    if (argc != 1 || argv[0] == nullptr)
        return 1;

    auto* result = static_cast<int*>(data);
    *result = std::atoi(argv[0]);

    return 0;
}

int callbackFloatTypeFunction(void* data, int argc, char** argv, char** azColName)
{
    if (argc != 1 || argv[0] == nullptr)
        return 1; 

    auto* result = static_cast<float*>(data);
    *result = std::atof(argv[0]);

    return 0; 
}





int callBackAlumbs(void* data, int argc, char** argv, char** azColName)
{
    auto& albumsList = *static_cast<std::list<Album>*>(data);
    Album album{ 0, "" };

    for (int i = 0; i < argc; ++i)
    {
        const std::string columnName = azColName[i];
        const char* value = argv[i];

        if (value == nullptr)
            continue;

        if (columnName == "USER_ID")
            album.setOwner(std::atoi(value));
        else if (columnName == "NAME")
            album.setName(value);
        else if (columnName == "CREATION_DATE")
            album.setCreationDate(value);
    }

    albumsList.push_back(std::move(album));
    return 0;
}

int callBackPicture(void* data, int argc, char** argv, char** azColName)
{
    auto& picList = *static_cast<std::list<Picture>*>(data);
    Picture pic{ 0, "" };

    for (int i = 0; i < argc; ++i)
    {
        const std::string columnName = azColName[i];
        const char* value = argv[i];

        if (value == nullptr)
            continue;


        if (std::string(azColName[i]) == "ID")
            pic.setId(atoi(argv[i]));
        else if (std::string(azColName[i]) == "NAME")
            pic.setName(argv[i]);
        else if (std::string(azColName[i]) == "LOCATION")
            pic.setPath(argv[i]);
        else if (std::string(azColName[i]) == "CREATION_DATE")
            pic.setCreationDate(argv[i]);
    }
    
    picList.push_back(pic);
    return 0;
}



int PictureCallbackFunction(void* data, int argc, char** argv, char** azColName)
{

    auto& picturesList = *static_cast<std::list<Picture>*>(data);
    Picture newPicture(0, "");
    for (int i = 0; i < argc; i++)
    {
        if (std::string(azColName[i]) == "ID")
            newPicture.setId(atoi(argv[i]));
        else if (std::string(azColName[i]) == "CREATION_DATE")
            newPicture.setCreationDate(argv[i]);
        else if (std::string(azColName[i]) == "LOCATION")
            newPicture.setPath(argv[i]);
        else if (std::string(azColName[i]) == "NAME")
            newPicture.setName(argv[i]);

    }

    picturesList.push_back(newPicture);
    return 0;
}



int callbackUser(void* _data, int argc, char** argv, char** azColName)
{
    auto& usersList = *static_cast<std::list<User>*>(_data);
    User newUser(0, "");

    for (int i = 0; i < argc; i++)
    {
        if (std::string(azColName[i]) == "ID")
            newUser.setId(atoi(argv[i]));
        else if (std::string(azColName[i]) == "NAME")
            newUser.setName(argv[i]);
    }

    usersList.push_back(newUser);
    return 0;
}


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

        return theEXEFunction(createTablesSQL);
	}
    return true;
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
    //the query :)
    std::string delAlbumQ = "DELETE FROM ALBUMS WHERE NAME = '" + albumName + "' AND USER_ID = '" + std::to_string(userId) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'ALBUMS';";
    theEXEFunction(delAlbumQ);

}



void DataBaseAccess::printAlbums()
{
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;
    this->_albums.clear();

    std::string theQurery = "SELECT USER_ID, NAME, CREATION_DATE FROM ALBUMS;";

    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callBackAlumbs, data, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }


    std::cout << " ------------ Albums list ------------ " << std::endl;
    for (const auto& alb : this->_albums)
    {
        std::cout << "Owner ID: " << alb.getOwnerId()<< std::endl
            << "Album name: " << alb.getName() << std::endl
            << "Creation date: " << alb.getCreationDate() << std::endl << std::endl;

    }
}




const std::list<Album> DataBaseAccess::getAlbums()
{
    this->_albums.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;

    std::string theQurery = "SELECT USER_ID, NAME, CREATION_DATE FROM ALBUMS;";

    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callBackAlumbs, data, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return this->_albums;
}

const std::list<Album> DataBaseAccess::getAlbumsOfUser(const User& user)
{
    this->_albums.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;

    std::string theQurery = "SELECT USER_ID, NAME, CREATION_DATE FROM ALBUMS WHERE USER_ID = '" + std::to_string(user.getId()) + "';";
    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callBackAlumbs, data, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return this->_albums;
}

Album DataBaseAccess::openAlbum(const std::string& albumName)
{
    this->_albums.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;
    int result;
    std::string theQuery = "SELECT USER_ID, NAME, CREATION_DATE FROM ALBUMS WHERE NAME = '" + albumName + "';";
    
    result = sqlite3_exec(this->_db, theQuery.c_str(), callBackAlumbs, data, &errMessage);

    //check if there are any ablum
    if (this->_albums.size() == 0)
        return Album(0, "");
    else
    {
        int id = 0;
		std::list<int> taggedUsersId;
		std::list<Picture> picturesList;
		picturesList.clear();
		taggedUsersId.clear();

		std::string theQuery3 = "SELECT ID FROM ALBUMS WHERE NAME = '" + albumName + "';";
        result = sqlite3_exec(this->_db, theQuery3.c_str(), callbackIntTypeFunction, &id, &errMessage);


		std::string theQuery4 = "SELECT * FROM PICTURES WHERE ALBUM_ID = " + std::to_string(id) + ";";
        result = sqlite3_exec(this->_db, theQuery4.c_str(), callBackPicture, &picturesList, &errMessage);


		for (const auto& picture : picturesList) // add pictures
		{
			this->_albums.back().addPicture(Picture(picture.getId(), picture.getName(), picture.getPath(), picture.getCreationDate())); // add picture

			std::string theQuery5 = "SELECT USER_ID FROM TAGS WHERE PICTURE_ID = " + std::to_string(picture.getId()) + ";";
            result = sqlite3_exec(this->_db, theQuery5.c_str(), callbackTags, &taggedUsersId, &errMessage);


			for (auto& userId : taggedUsersId)
			{
				this->_albums.back().tagUserInPicture(userId, picture.getName()); // add tag
			}
		}

		return this->_albums.back();
    }

}

User DataBaseAccess::getUser(int userId)
{
    this->_users.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_users;

    std::string theQurery = "SELECT * FROM USERS WHERE ID = '" + std::to_string(userId) + "';";
    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callbackUser, data, &errMessage) == SQLITE_OK;
    

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;

    }
    //if we got no users at all :(
    if (this->_users.size() == 0)
        return User(0, "");
    
    return this->_users.back();
}

void DataBaseAccess::addPictureToAlbumByName(const std::string& albumName, const Picture& picture)
{
    std::string theQurery = "INSERT INTO PICTURES (NAME, LOCATION, CREATION_DATE, ALBUM_ID) VALUES ('" + picture.getName() + "',  '" + picture.getPath() + "', '" + picture.getCreationDate() + "' , (SELECT ID FROM ALBUMS WHERE NAME = '" + albumName + "' )); ";
    theEXEFunction(theQurery);


}

void DataBaseAccess::removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName)
{
    std::string theQuery1 = "DELETE FROM PICTURES WHERE NAME = '" + pictureName + "' and ALBUM_ID = (SELECT ID FROM ALBUMS WHERE NAME = '" + albumName + "' ); DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'PICTURES';";
    theEXEFunction(theQuery1);

    std::string theQuery2 = "DELETE FROM TAGS WHERE PICTURE_ID=(SELECT ID FROM PICTURES WHERE ALBUM_ID=(SELECT ID FROM ALBUMS WHERE NAME = '" + albumName + "') AND NAME='" + pictureName + "'); DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'TAGS';";
    theEXEFunction(theQuery2);
}


void DataBaseAccess::createAlbum(const Album& album)
{
    std::string createAlbumQ = "INSERT INTO USERS (NAME, CREATION_DATE, USER_ID) VALUES ('" + album.getName() + ", " + album.getCreationDate() + ", " + std::to_string(album.getOwnerId()) + "'; ";
    theEXEFunction(createAlbumQ);

}

bool DataBaseAccess::doesAlbumExists(const std::string& albumName, int userId)
{
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;
    this->_albums.clear();

    std::string theQurery = "SELECT NAME FROM ALBUMS WHERE USER_ID= '" + std::to_string(userId) + "' AND NAME = '" + albumName + "';";
    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callBackAlumbs, data, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return !this->_albums.empty();

}


void DataBaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string tagUserQ = "INSERT INTO TAGS (PICTURE_ID, USER_ID) VALUES ((SELECT PICTURES.ID FROM PICTURES INNER JOIN ALBUMS ON PICTURES.ALBUM_ID = ALBUMS.ID WHERE PICTURES.NAME = \"" + pictureName + "\" AND ALBUMS.NAME = \"" + albumName + "\"), " + std::to_string(userId) + ");";
    theEXEFunction(tagUserQ);
}

void DataBaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string unTagPicQ = "DELETE FROM TAGS WHERE PICTURE_ID=(SELECT ID FROM PICTURES WHERE ALBUM_ID=(SELECT ID FROM ALBUMS WHERE NAME= '" + albumName + "') AND NAME = '" + pictureName + "' ) AND USER_ID = '" + std::to_string(userId) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'TAGS';";
    theEXEFunction(unTagPicQ);
}

void DataBaseAccess::printUsers()
{
    this->_users.clear();
    std::string theQurery = "SELECT * FROM USERS;";
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_users;

    SQL_OK = sqlite3_exec(this->_db, theQurery.c_str(), callbackUser, data, &errMessage) == SQLITE_OK ;
    
    if (SQL_OK != SQLITE_OK) 
    {
        std::cerr << "SQL error: " << (errMessage ? errMessage : "Unknown") << std::endl;
        sqlite3_free(errMessage);
    }

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;

    }
    
    //print all the users 
    std::cout << "---USER LIST---" << std::endl;
    for (const auto& theUser : this->_users)
    {
        std::cout << "ID: " << theUser.getId() << std::endl;
        std::cout << "USER: " << theUser.getName() << std::endl;
    }


}

void DataBaseAccess::createUser(User& user)
{
    std::string createUSerQ = "INSERT INTO USERS (ID,NAME) VALUES ('" + std::to_string(user.getId()) + ", " + user.getName() + "');";
    theEXEFunction(createUSerQ);
}

void DataBaseAccess::deleteUser(const User& user)
{
    std::string deleteUserQ = "DELETE FROM USERS WHERE ID= '" + std::to_string(user.getId()) + "'; DELETE FROM SQLITE_SEQUENCE WHERE NAME = 'USERS';";
    theEXEFunction(deleteUserQ);
}

bool DataBaseAccess::doesUserExists(int userId)
{
    this->_users.clear(); //Prevent dupe data

    std::string theQuery = "SELECT NAME FROM USERS WHERE ID = '" + std::to_string(userId) + "';";
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_users;

    SQL_OK = sqlite3_exec(this->_db, theQuery.c_str(), callbackUser, data, &errMessage) == SQLITE_OK;

    if (SQL_OK != SQLITE_OK)
    {
        std::cerr << "SQL error: " << (errMessage ? errMessage : "Unknown") << std::endl;
        sqlite3_free(errMessage);
    }

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;

    }
    return !this->_users.empty();// if empty there is no such user
}

int DataBaseAccess::countAlbumsOwnedOfUser(const User& user)
{
    this->_albums.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_albums;
    int amount = 0;

    std::string theQuery = "SELECT ID FROM ALBUMS WHERE USER_ID = '" + std::to_string(user.getId()) + "';";
    SQL_OK = sqlite3_exec(this->_db, theQuery.c_str(), callBackAlumbs, data, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    for (const auto& it: this->_albums)
    {
        amount++;
    }

    return amount;
    
}

int DataBaseAccess::countAlbumsTaggedOfUser(const User& user)
{

    int amount = 0;

    char* errMessage = nullptr;
    bool SQL_OK = false;

    std::string theQuery = "SELECT COUNT(DISTINCT ALBUMS.ID) FROM ALBUMS INNER JOIN PICTURES ON ALBUMS.ID=PICTURES.ALBUM_ID	INNER JOIN TAGS	ON PICTURES.ID=TAGS.PICTURE_ID WHERE TAGS.USER_ID = '" + std::to_string(user.getId()) + "';";

    SQL_OK = sqlite3_exec(this->_db, theQuery.c_str(), callbackIntTypeFunction, &amount, &errMessage) == SQLITE_OK;

    if (errMessage != nullptr)  
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return amount;
}

int DataBaseAccess::countTagsOfUser(const User& user)
{
    int amount = 0;
    char* errMessage = nullptr;

    std::string theQuery = "SELECT COUNT(ID) FROM TAGS WHERE USER_ID = " + std::to_string(user.getId()) + ";";

    int result = sqlite3_exec(this->_db, theQuery.c_str(), callbackIntTypeFunction, &amount, &errMessage);

    if (result != SQLITE_OK) 
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return amount;
}

float DataBaseAccess::averageTagsPerAlbumOfUser(const User& user)
{
    float average = 0;
    char* errMessage = nullptr;

    std::string theQuery = "SELECT 1.0*COUNT(PICTURE_ID)/COUNT(DISTINCT ALBUMS.ID) FROM ALBUMS INNER JOIN PICTURES ON ALBUMS.ID=PICTURES.ALBUM_ID INNER JOIN TAGS ON PICTURES.ID=TAGS.PICTURE_ID WHERE TAGS.USER_ID = '" + std::to_string(user.getId()) + "';";
    int result = sqlite3_exec(this->_db, theQuery.c_str(), callbackFloatTypeFunction, &average, &errMessage);

    if (result != SQLITE_OK)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;
    }

    return average;

}

User DataBaseAccess::getTopTaggedUser()
{

    this->_users.clear();
    char* errMessage = nullptr;
    bool SQL_OK = false;
    void* data = &this->_users;

    std::string theQuery = "SELECT ID, NAME FROM USERS WHERE ID=(SELECT USER_ID FROM TAGS GROUP BY USER_ID ORDER BY COUNT(ID) DESC LIMIT 1);";

    SQL_OK = sqlite3_exec(this->_db, theQuery.c_str(), callbackUser, data, &errMessage) == SQLITE_OK;


    if (errMessage != nullptr)
    {
        std::cerr << "NICE!, You got yourself a SQL ERROR:" << errMessage << std::endl;

    }
    

    if (this->_users.size() == 0)
        return User(0, ""); 
    else
        return this->_users.back(); 
}

Picture DataBaseAccess::getTopTaggedPicture()
{
    std::list<Picture> listOfPictures;
    char* errMessage = nullptr;
    listOfPictures.clear();
    int result;
    std::string theQuery = "SELECT ID, NAME, LOCATION, CREATION_DATE FROM PICTURES WHERE ID=(SELECT PICTURE_ID FROM TAGS GROUP BY PICTURE_ID ORDER BY COUNT(ID) DESC LIMIT 1);";

    result = sqlite3_exec(this->_db, theQuery.c_str(), callBackPicture, &listOfPictures, &errMessage);


    if (listOfPictures.size() == 0)
        return Picture(0, "");
    else
        return listOfPictures.back();
}

std::list<Picture> DataBaseAccess::getTaggedPicturesOfUser(const User& user)
{
    std::list<Picture> listOfPictures;
    char* errMessage = nullptr;
    listOfPictures.clear();
    int result;

    std::string theQuery = "SELECT PICTURES.ID, NAME, LOCATION, CREATION_DATE FROM PICTURES INNER JOIN TAGS ON TAGS.PICTURE_ID = PICTURES.ID WHERE TAGS.USER_ID = '" + std::to_string(user.getId()) + "';";
    result = sqlite3_exec(this->_db, theQuery.c_str(), callBackPicture, &listOfPictures, &errMessage);


    return listOfPictures;
}



