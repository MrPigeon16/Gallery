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
	void createAlbum(const Album& album) override;
	bool doesAlbumExists(const std::string& albumName, int userId) override;
	void printAlbums() override;


	const std::list<Album> getAlbums() override;
	const std::list<Album> getAlbumsOfUser(const User& user) override;
	Album openAlbum(const std::string& albumName) override; //not ready
	
	//Picture
	void addPictureToAlbumByName(const std::string& albumName, const Picture& picture) override;
	void removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) override;

	void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;


	//user
	User getUser(int userId) override;
	void printUsers() override;
	void createUser(User& user) override;
	void deleteUser(const User& user)  override;
	bool doesUserExists(int userId) override;


	//userStatsics
	int countAlbumsOwnedOfUser(const User& user) override;
	int countAlbumsTaggedOfUser(const User& user) override;
	int countTagsOfUser(const User& user) override;
	float averageTagsPerAlbumOfUser(const User& user) override;



	User getTopTaggedUser() override;
	Picture getTopTaggedPicture() override;
	std::list<Picture> getTaggedPicturesOfUser(const User& user) override;
private:
	sqlite3* _db;
	std::list<Album> _albums;
	std::list<User> _users;

	bool theEXEFunction(const std::string command);

};