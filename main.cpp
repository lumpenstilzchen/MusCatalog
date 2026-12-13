#include "catalog.h"
#include <iostream>
#include <string>

int main() {
    Catalog catalog;

    // Load catalog from file at startup
    catalog.loadFromFile("catalog.txt");

    int choice;

    do {
        std::cout << std::endl << "=== MUSIC CATALOG ===" << std::endl;
        std::cout << "1. Add artist" << std::endl;
        std::cout << "2. Add album" << std::endl;
        std::cout << "3. Add track" << std::endl;
        std::cout << "4. Create playlist" << std::endl;
        std::cout << "5. Add track to playlist" << std::endl;
        std::cout << "6. Show all" << std::endl;
        std::cout << "7. Save catalog" << std::endl;
        std::cout << "8. Load catalog" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choose an action: ";
        std::cin >> choice;

        switch (choice) {
        case 1: {
            std::string name;
            std::cout << "Enter artist name: ";
            std::cin.ignore();
            std::getline(std::cin, name);
            catalog.addArtist(name);
            std::cout << "Artist added!" << std::endl;
            break;
        }

        case 2: {
            std::string title;
            int year, artistIndex;
            std::cout << "Enter album title: ";
            std::cin.ignore();
            std::getline(std::cin, title);
            std::cout << "Enter release year: ";
            std::cin >> year;
            std::cout << "Select artist (0-" << catalog.getArtistCount() - 1
                << ", -1 if none): ";
            std::cin >> artistIndex;

            Artist* artist = nullptr;
            if (artistIndex >= 0 && artistIndex < catalog.getArtistCount()) {
                artist = catalog.getArtist(artistIndex);
            }
            catalog.addAlbum(title, year, artist);
            std::cout << "Album added!" << std::endl;
            break;
        }

        case 3: {
            std::string title, genre;
            int duration, artistIndex, albumIndex;
            std::cout << "Enter track title: ";
            std::cin.ignore();
            std::getline(std::cin, title);
            std::cout << "Enter duration (sec): ";
            std::cin >> duration;
            std::cout << "Enter genre: ";
            std::cin.ignore();
            std::getline(std::cin, genre);
            std::cout << "Select artist (0-" << catalog.getArtistCount() - 1
                << ", -1 if none): ";
            std::cin >> artistIndex;
            std::cout << "Select album (0-" << catalog.getAlbumCount() - 1
                << ", -1 if none): ";
            std::cin >> albumIndex;

            Artist* artist = nullptr;
            Album* album = nullptr;
            if (artistIndex >= 0 && artistIndex < catalog.getArtistCount()) {
                artist = catalog.getArtist(artistIndex);
            }
            if (albumIndex >= 0 && albumIndex < catalog.getAlbumCount()) {
                album = catalog.getAlbum(albumIndex);
            }
            catalog.addTrack(title, duration, genre, artist, album);
            std::cout << "Track added!" << std::endl;
            break;
        }

        case 4: {
            std::string name;
            std::cout << "Enter playlist name: ";
            std::cin.ignore();
            std::getline(std::cin, name);
            catalog.createPlaylist(name);
            std::cout << "Playlist created!" << std::endl;
            break;
        }

        case 5: {
            int playlistIndex, trackIndex;
            std::cout << "Select playlist (0-" << catalog.getPlaylistCount() - 1 << "): ";
            std::cin >> playlistIndex;
            std::cout << "Select track (0-" << catalog.getTrackCount() - 1 << "): ";
            std::cin >> trackIndex;

            if (playlistIndex >= 0 && playlistIndex < catalog.getPlaylistCount() &&
                trackIndex >= 0 && trackIndex < catalog.getTrackCount()) {
                catalog.getPlaylist(playlistIndex)->addTrack(catalog.getTrack(trackIndex));
                std::cout << "Track added to playlist!" << std::endl;
            }
            else {
                std::cout << "Invalid index!" << std::endl;
            }
            break;
        }

        case 6: {
            catalog.printAll();
            break;
        }

        case 7: {
            catalog.saveToFile("catalog.txt");
            std::cout << "Catalog saved to catalog.txt" << std::endl;
            break;
        }

        case 8: {
            catalog.loadFromFile("catalog.txt");
            break;
        }

        case 0: {
            // Save before exit
            catalog.saveToFile("catalog.txt");
            std::cout << "Catalog saved. Exiting..." << std::endl;
            break;
        }

        default: {
            std::cout << "Invalid choice!" << std::endl;
        }
        }
    } while (choice != 0);

    return 0;
}
