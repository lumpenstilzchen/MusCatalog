#pragma once

#include <string>
#include <vector>

class Track;
class Album;
class Artist;
class Playlist;

class Track {
private:
    std::string title;
    int duration;
    std::string genre;
    Album* album;
    Artist* artist;

public:
    // constructor
    Track(std::string t, int d, std::string g);

    // getters
    std::string getTitle() const;
    int getDuration() const;
    std::string getGenre() const;
    Album* getAlbum() const;
    Artist* getArtist() const;

    // setters
    void setAlbum(Album* a);
    void setArtist(Artist* a);

    void printInfo() const;
};

class Artist {
private:
    std::string name;
    std::vector<Album*> albums;
    std::vector<Track*> tracks;

public:
    // constructor
    Artist(std::string n);

    // getters
    std::string getName() const;
    int getAlbumCount() const;
    int getTrackCount() const;
    const std::vector<Album*>& getAlbums() const;
    const std::vector<Track*>& getTracks() const;

    // add
    void addAlbum(Album* a);
    void addTrack(Track* t);

    void printInfo() const;
};

class Album {
private:
    std::string title;
    int year;
    Artist* artist;
    std::vector<Track*> tracks;

public:
    // constructor
    Album(std::string t, int y);

    // getters
    std::string getTitle() const;
    int getYear() const;
    Artist* getArtist() const;
    int getTrackCount() const;
    const std::vector<Track*>& getTracks() const;

    // setters
    void setArtist(Artist* a);

    // add
    void addTrack(Track* t);

    void printInfo() const;
};

class Playlist {
private:
    std::string name;
    std::vector<Track*> tracks;

public:
    // constructor
    Playlist(std::string n);

    // getters
    std::string getName() const;
    int getTrackCount() const;
    const std::vector<Track*>& getTracks() const;

    // add
    void addTrack(Track* t);

    void printInfo() const;
};

class Catalog {
private:
    std::vector<Track*> tracks;
    std::vector<Album*> albums;
    std::vector<Artist*> artists;
    std::vector<Playlist*> playlists;

public:
    // destructor (owner of all objects)
    ~Catalog();

    // add
    Artist* addArtist(std::string name);
    Album* addAlbum(std::string title, int year, Artist* artist = nullptr);
    Track* addTrack(std::string title, int duration, std::string genre, Artist* artist = nullptr, Album* album = nullptr);
    Playlist* createPlaylist(std::string name);

    // getters (counts)
    int getTrackCount() const;
    int getAlbumCount() const;
    int getArtistCount() const;
    int getPlaylistCount() const;

    // getters (index)
    Track* getTrack(int index) const;
    Album* getAlbum(int index) const;
    Artist* getArtist(int index) const;
    Playlist* getPlaylist(int index) const;

    void printAll() const;

    // file operations
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};
