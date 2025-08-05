#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <vector>


std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> result;
    std::string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes) {
            result.push_back(current);
            current.clear();
        }
        else {
            current += c;
        }
    }
    result.push_back(current);
    return result;
}

void trimQuotes(std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
    }
}

void downloadSong(const std::string& song, const std::string& artist, const std::string& folder) {
    
    std::string query = artist + " " + song;

    
    std::string command = "yt-dlp -f bestaudio --extract-audio --audio-format mp3 --output \""
                          + folder + "/%(title)s.%(ext)s\" 'ytsearch1:\""
                          + query + "\"'";

    std::cout << "[+] Indiriliyor: " << query << std::endl;
    int ret = system(command.c_str());
    if (ret != 0) {
        std::cerr << "Indirme hatasi: " << query << std::endl;
    }
}

int main() {
    std::string csvFile, outputFolder;

    std::cout << "CSV dosya yolunu girin: ";
    std::getline(std::cin, csvFile);

    std::cout << "Indirme klasoru yolunu girin: ";
    std::getline(std::cin, outputFolder);

    
    std::filesystem::create_directories(outputFolder);

    std::ifstream file(csvFile);
    if (!file.is_open()) {
        std::cerr << "CSV dosyasi acilamadi!" << std::endl;
        return 1;
    }

    std::string header;
    std::getline(file, header);

    std::string line;
    while (std::getline(file, line)) {
 
       auto fields = splitCSVLine(line);

        
        if (fields.size() < 4) {
            std::cerr << "Satir format hatasi: " << line << std::endl;
            continue;
        }

        std::string trackUri = fields[0];
        std::string trackName = fields[1];
        std::string albumName = fields[2];
        std::string artistName = fields[3];

        trimQuotes(trackName);
        trimQuotes(artistName);

        if (!trackName.empty() && !artistName.empty()) {
            downloadSong(trackName, artistName, outputFolder);
        }
    }

    file.close();
    std::cout << "Tum sarkilar indirildi." << std::endl;
    return 0;
}
