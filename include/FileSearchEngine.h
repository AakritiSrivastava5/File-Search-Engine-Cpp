#pragma once
#include <string>
#include <vector>
#include <queue>
#include <ctime>
#include <mutex>
#include <filesystem>
#include <cstdint>


struct FileInfo{
    std::string path;
    std::string name;
    uintmax_t size;
    std::time_t modifiedTime;
};

class FileSearchEngine{
    private:
    std::vector<FileInfo>files; //stores all indexed files
    std::mutex mtx;  //thread safety
    void indexThread(std::queue<std::string>&dirs);

    public:
    void indexFiles(const std::string &FolderPath,int numThreads=4);
    std::vector<FileInfo>searchFiles(const std::string& keyword,const std::string& fileType="");
    void displayResults(const std::vector<FileInfo>& results)const;
    void exportToCSV(const std::vector<FileInfo>& results,const std::string &filename="results.csv")const;

};