#pragma once
#include "IDataAccess.h"
#include "sqlite3.h"
#include <io.h>
#define DB_NAME "GalleryDB.db"


class DataBaseAccess : public IDataAccess
{
public:
	bool open() override;
	void close() override;
	void clear() override;

	void closeAlbum(Album& pAlbum) override;
	void deleteAlbum( const std::string& albumName,int userId) override;
	
	void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;

	void createUser(User& user) override;
	void deleteUser(const User& user)  override;

private:
	sqlite3* _db;
	std::list<Album> _albums;
	std::list<User> _users;

};