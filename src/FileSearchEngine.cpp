#include "FileSearchEngine.h"
#include <iostream>
#include <iomanip>
#include <filesystem>
#include <thread>
#include <fstream>
#include <algorithm>

namespace fs=std::filesystem;

//thread function to index files
void FileSearchEngine::indexThread(std::queue<std::string>& dirs)
{
    while(true)
    {
        std::string currentDir;
        //lock queue to pop a directory
        {
            std::lock_guard<std::mutex> lock(mtx);
            if(dirs.empty())
            {
                break;
            }
            currentDir=dirs.front();
            dirs.pop();
        }
        for(const auto& entry:fs::directory_iterator(currentDir))
        {
            if(entry.is_directory())
            {
                std::lock_guard<std::mutex> lock(mtx);
                dirs.push(entry.path().string());
            }
            else if(entry.is_regular_file())
            {
                FileInfo info;
                info.path=entry.path().string();
                info.name=entry.path().filename().string();
                info.size=fs::file_size(entry.path());

                // Convert last_write_time to time_t safely

                auto ftime=fs::last_write_time(entry);
                auto sctp=std::chrono::time_point_cast<std::chrono::system_clock::duration>(ftime-fs::file_time_type::clock::now()+std::chrono::system_clock::now());
                info.modifiedTime=std::chrono::system_clock::to_time_t(sctp);

                // Lock vector to push file info
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    files.push_back(info);
                }
            }
        }
    }
}

//index all files in folder using multithreading
void FileSearchEngine::indexFiles(const std::string &Folderpath,int numThread)
{
    std::queue<std::string>dirs;
    dirs.push(Folderpath);
    std::vector<std::thread>threads;
    for(int i=0;i<numThread;i++)
    {
        threads.emplace_back(&FileSearchEngine::indexThread,this,std::ref(dirs));
    }
    for(auto &t:threads)
    {
        t.join();//wait for all thread to finish
    }
}

// Search files by keyword and optional type filter
std::vector<FileInfo> FileSearchEngine::searchFiles(const std::string& keyword, const std::string& fileType)
{
    std::vector<FileInfo>results;
    std::string lowerkeyword=keyword;
    std::transform(lowerkeyword.begin(),lowerkeyword.end(),lowerkeyword.begin(),::tolower);
    for(const auto& file:files)
    {
        std::string lowername=file.name;
        std::transform(lowername.begin(),lowername.end(),lowername.begin(),::tolower);
        bool matchesName=lowername.find(lowerkeyword)!=std::string::npos;
        bool matchesType=fileType.empty()||lowername.find(fileType)!=std::string::npos;
        bool matchesContent=false;


        //First we search in file name
        // If not found, then we search inside file line by line
        if((fileType==".txt"||fileType.empty())&&!matchesName)
        {
            std::ifstream fin(file.path);
            if(fin)
            {
                std::string line;
                while(getline(fin,line))
                {
                    std::string lowerline=line;
                    std::transform(lowerline.begin(),lowerline.end(),lowerline.begin(),::tolower);
                    if(lowerline.find(lowerkeyword)!=std::string::npos)
                    {
                        matchesContent=true;
                        break;
                    }
                }
            }
        }
        if((matchesName&&matchesType)||matchesContent)
        {
            results.push_back(file);
        }
    }
        return results;
}
//display search results neatly
void FileSearchEngine::displayResults(const std::vector<FileInfo>&results)const
{
    if(results.empty())
    {
        std::cout<<"No files found matching the criteria."<<"\n";
        return;
    }
    std::cout<<"\nFound"<<results.size()<<" file(s):\n";
    std::cout<<std::left<<std::setw(50)<<"File Path"<<std::setw(30)<<"File Name"<<std::setw(10)<<"Size(Bytes)"<<"Last Modified\n";
    std::cout<<std::string(110,'-')<<"\n";

    for(const auto&file:results)
    {
        std::cout<<std::left<<std::setw(50)<<file.path<<std::setw(30)<<file.name<<std::setw(10)<<file.size<<std::put_time(std::localtime(&file.modifiedTime),"%Y-%m-%d %H:%M:%S")<<"\n";
    }
}
//export to csv file
void FileSearchEngine::exportToCSV(const std::vector<FileInfo>& results,const std::string &filename)const
{
    std::ofstream fout(filename);
    if(!fout)
    {
        std::cerr<<"ERROR:cannot open file for writing:"<<filename<<"\n";
        return;
    }
    fout<<"File Path,File Name,Size(Bytes),Last Modified\n";
    for(const auto&file:results)
    {
        fout<<'"'<<file.path<<"\","
            <<'"'<<file.name<<"\","
            <<file.size<<","
            <<'"'<<std::put_time(std::localtime(&file.modifiedTime),"%Y-%m-%d %H:%M:%S")<<"\"\n";
    }
    fout.close();
    std::cout<<"Results exported to "<<filename<<"\n";
}

