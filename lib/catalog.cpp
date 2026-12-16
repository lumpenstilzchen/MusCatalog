#include "catalog.h"
#include <iostream>
#include <fstream>
#include <sstream>

// findIndex function (for saveToFile method)
template<typename T>
int findIndex(const std::vector<T*>& vec, const T* item) {
    if (!item) return -1;
    for (size_t i = 0; i < vec.size(); i++) {
        if (vec[i] == item) {
            return static_cast<int>(i);
        }
    }
    return -1;
}


// TRACK
Track::Track(std::string t, int d, std::string g)
    : title(t), duration(d), genre(g), album(nullptr), artist(nullptr) {
}

std::string Track::getTitle() const { return title; }
int Track::getDuration() const { return duration; }
std::string Track::getGenre() const { return genre; }
Album* Track::getAlbum() const { return album; }
Artist* Track::getArtist() const { return artist; }

void Track::setAlbum(Album* a) { album = a; }
void Track::setArtist(Artist* a) { artist = a; }

void Track::printInfo() const {
    std::cout << "  Track: " << title << " (" << duration << " sec, " << genre << ")";
    if (artist) std::cout << " - " << artist->getName();
    if (album) std::cout << " [Album: " << album->getTitle() << "]";
    std::cout << std::endl;
}


// ARTIST
Artist::Artist(std::string n) : name(n) {}

std::string Artist::getName() const { return name; }
int Artist::getAlbumCount() const { return static_cast<int>(albums.size()); }
int Artist::getTrackCount() const { return static_cast<int>(tracks.size()); }
const std::vector<Album*>& Artist::getAlbums() const { return albums; }
const std::vector<Track*>& Artist::getTracks() const { return tracks; }

void Artist::addAlbum(Album* a) {
    if (a) albums.push_back(a);
}

void Artist::addTrack(Track* t) {
    if (t) tracks.push_back(t);
}

void Artist::printInfo() const {
    std::cout << "Artist: " << name << std::endl;
    std::cout << "  Albums: " << albums.size() << ", Tracks: " << tracks.size() << std::endl;
}


// ALBUM
Album::Album(std::string t, int y) : title(t), year(y), artist(nullptr) {}

std::string Album::getTitle() const { return title; }
int Album::getYear() const { return year; }
Artist* Album::getArtist() const { return artist; }
int Album::getTrackCount() const { return static_cast<int>(tracks.size()); }
const std::vector<Track*>& Album::getTracks() const { return tracks; }

void Album::setArtist(Artist* a) { artist = a; }

void Album::addTrack(Track* t) {
    if (!t) return;
    tracks.push_back(t);
    t->setAlbum(this);
}

void Album::printInfo() const {
    std::cout << "Album: " << title << " (" << year << ")" << std::endl;
    if (artist) std::cout << "  Artist: " << artist->getName() << std::endl;
    std::cout << "  Tracks: " << tracks.size() << std::endl;
}


// PLAYLIST
Playlist::Playlist(std::string n) : name(n) {}

std::string Playlist::getName() const { return name; }
int Playlist::getTrackCount() const { return static_cast<int>(tracks.size()); }
const std::vector<Track*>& Playlist::getTracks() const { return tracks; }

void Playlist::addTrack(Track* t) {
    if (t) tracks.push_back(t);
}

void Playlist::printInfo() const {
    std::cout << "Playlist: " << name << std::endl;
    std::cout << "  Tracks: " << tracks.size() << std::endl;
    for (int i = 0; i < static_cast<int>(tracks.size()); i++) {
        tracks[i]->printInfo();
    }
}


// CATALOG
Catalog::~Catalog() {
    for (Track* t : tracks) delete t;
    for (Album* a : albums) delete a;
    for (Artist* a : artists) delete a;
    for (Playlist* p : playlists) delete p;
}

Artist* Catalog::addArtist(std::string name) {
    Artist* a = new Artist(name);
    artists.push_back(a);
    return a;
}

Album* Catalog::addAlbum(std::string title, int year, Artist* artist) {
    Album* a = new Album(title, year);
    if (artist) {
        a->setArtist(artist);
        artist->addAlbum(a);
    }
    albums.push_back(a);
    return a;
}

Track* Catalog::addTrack(std::string title, int duration, std::string genre,
    Artist* artist, Album* album) {
    Track* t = new Track(title, duration, genre);
    if (artist) {
        t->setArtist(artist);
        artist->addTrack(t);
    }
    if (album) album->addTrack(t);
    tracks.push_back(t);
    return t;
}

Playlist* Catalog::createPlaylist(std::string name) {
    Playlist* p = new Playlist(name);
    playlists.push_back(p);
    return p;
}

int Catalog::getTrackCount() const { return static_cast<int>(tracks.size()); }
int Catalog::getAlbumCount() const { return static_cast<int>(albums.size()); }
int Catalog::getArtistCount() const { return static_cast<int>(artists.size()); }
int Catalog::getPlaylistCount() const { return static_cast<int>(playlists.size()); }

Track* Catalog::getTrack(int index) const {
    if (index < 0 || index >= static_cast<int>(tracks.size())) return nullptr;
    return tracks[index];
}

Album* Catalog::getAlbum(int index) const {
    if (index < 0 || index >= static_cast<int>(albums.size())) return nullptr;
    return albums[index];
}

Artist* Catalog::getArtist(int index) const {
    if (index < 0 || index >= static_cast<int>(artists.size())) return nullptr;
    return artists[index];
}

Playlist* Catalog::getPlaylist(int index) const {
    if (index < 0 || index >= static_cast<int>(playlists.size())) return nullptr;
    return playlists[index];
}

void Catalog::printAll() const {
    std::cout << std::endl << "=== ALL ARTISTS ===" << std::endl;
    for (Artist* a : artists) a->printInfo();

    std::cout << std::endl << "=== ALL ALBUMS ===" << std::endl;
    for (Album* a : albums) a->printInfo();

    std::cout << std::endl << "=== ALL TRACKS ===" << std::endl;
    for (Track* t : tracks) t->printInfo();

    std::cout << std::endl << "=== ALL PLAYLISTS ===" << std::endl;
    for (Playlist* p : playlists) p->printInfo();
}

// SAVE TO FILE
void Catalog::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open file " << filename << " for writing" << std::endl;
        return;
    }

    // save tracks
    file << "TRACKS" << std::endl;
    file << tracks.size() << std::endl;
    for (Track* t : tracks) {
        int artistIdx = findIndex(artists, t->getArtist());
        int albumIdx = findIndex(albums, t->getAlbum());
        file << t->getTitle() << "|" << t->getDuration() << "|"
            << t->getGenre() << "|" << artistIdx << "|" << albumIdx << std::endl;
    }

    // save albums
    file << "ALBUMS" << std::endl;
    file << albums.size() << std::endl;
    for (Album* a : albums) {
        int artistIdx = findIndex(artists, a->getArtist());
        file << a->getTitle() << "|" << a->getYear() << "|" << artistIdx << std::endl;

        // save track indices
        file << a->getTrackCount();
        for (Track* t : a->getTracks()) {
            file << " " << findIndex(tracks, t);
        }
        file << std::endl;
    }

    // save artists
    file << "ARTISTS" << std::endl;
    file << artists.size() << std::endl;
    for (Artist* ar : artists) {
        file << ar->getName() << "|0|"; // 0 - placeholder for bio

        // save album indices
        file << ar->getAlbumCount();
        for (Album* a : ar->getAlbums()) {
            file << " " << findIndex(albums, a);
        }
        file << "|";

        // save track indices
        file << ar->getTrackCount();
        for (Track* t : ar->getTracks()) {
            file << " " << findIndex(tracks, t);
        }
        file << std::endl;
    }

    // save playlists
    file << "PLAYLISTS" << std::endl;
    file << playlists.size() << std::endl;
    for (Playlist* p : playlists) {
        file << p->getName() << "|" << p->getTrackCount();
        for (Track* t : p->getTracks()) {
            file << " " << findIndex(tracks, t);
        }
        file << std::endl;
    }

    file.close();
}

// LOAD FROM FILE
void Catalog::loadFromFile(const std::string& filename) {
    for (Track* t : tracks) delete t;       // clearing before loading
    tracks.clear();

    for (Album* a : albums) delete a;
    albums.clear();

    for (Artist* a : artists) delete a;
    artists.clear();

    for (Playlist* p : playlists) delete p;
    playlists.clear();

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "No save file found. Starting with empty catalog." << std::endl;
        return;
    }

    std::string line;

    // load tracks
    std::getline(file, line); // "TRACKS"
    std::getline(file, line);
    int trackCount = std::stoi(line);

    for (int i = 0; i < trackCount; i++) {
        std::getline(file, line);
        std::stringstream ss(line);
        std::string title, genre;
        int duration, artistIdx, albumIdx;

        std::getline(ss, title, '|');
        ss >> duration;
        ss.ignore();
        std::getline(ss, genre, '|');
        ss >> artistIdx;
        ss.ignore();
        ss >> albumIdx;

        Track* t = new Track(title, duration, genre);
        tracks.push_back(t);
    }

    // load albums
    std::getline(file, line); // "ALBUMS"
    std::getline(file, line);
    int albumCount = std::stoi(line);

    for (int i = 0; i < albumCount; i++) {
        std::getline(file, line);
        std::stringstream ss(line);
        std::string title;
        int year, artistIdx;

        std::getline(ss, title, '|');
        ss >> year;
        ss.ignore();
        ss >> artistIdx;

        Album* a = new Album(title, year);
        albums.push_back(a);

        // read track indices
        std::getline(file, line);
        std::stringstream ss2(line);
        int numTracks;
        ss2 >> numTracks;

        for (int j = 0; j < numTracks; j++) {
            int trackIdx;
            ss2 >> trackIdx;
            if (trackIdx >= 0 && trackIdx < static_cast<int>(tracks.size())) {
                a->addTrack(tracks[trackIdx]);
            }
        }

        if (artistIdx >= 0 && artistIdx < static_cast<int>(artists.size())) {
            a->setArtist(artists[artistIdx]);
        }
    }

    // load artists
    std::getline(file, line); // "ARTISTS"
    std::getline(file, line);
    int artistCount = std::stoi(line);

    for (int i = 0; i < artistCount; i++) {
        std::getline(file, line);
        std::stringstream ss(line);
        std::string name;

        std::getline(ss, name, '|');
        Artist* ar = new Artist(name);
        artists.push_back(ar);

        // skip placeholder
        std::string placeholder;
        std::getline(ss, placeholder, '|');

        // read album indices
        int numAlbums;
        ss >> numAlbums;

        for (int j = 0; j < numAlbums; j++) {
            int albumIdx;
            ss >> albumIdx;
            if (albumIdx >= 0 && albumIdx < static_cast<int>(albums.size())) {
                ar->addAlbum(albums[albumIdx]);
            }
        }

        ss.ignore();
        std::string temp;
        std::getline(ss, temp, '|');

        // read track indices
        std::stringstream ss2(temp);
        int numTracks;
        ss2 >> numTracks;

        for (int j = 0; j < numTracks; j++) {
            int trackIdx;
            ss2 >> trackIdx;
            if (trackIdx >= 0 && trackIdx < static_cast<int>(tracks.size())) {
                ar->addTrack(tracks[trackIdx]);
            }
        }
    }

    // load playlists
    std::getline(file, line); // "PLAYLISTS"
    std::getline(file, line);
    int playlistCount = std::stoi(line);

    for (int i = 0; i < playlistCount; i++) {
        std::getline(file, line);
        std::stringstream ss(line);
        std::string name;

        std::getline(ss, name, '|');
        Playlist* p = new Playlist(name);
        playlists.push_back(p);

        // read track indices
        int numTracks;
        ss >> numTracks;

        for (int j = 0; j < numTracks; j++) {
            int trackIdx;
            ss >> trackIdx;
            if (trackIdx >= 0 && trackIdx < static_cast<int>(tracks.size())) {
                p->addTrack(tracks[trackIdx]);
            }
        }
    }

    file.close();
    std::cout << "Catalog loaded from " << filename << std::endl;
}
