

#include<iostream>
#include "FileSearchEngine.h"

void print()
{
    std::cout<<"\n=== File Search Menu ===\n";
    std::cout<<"1. Search by keyword\n";
    std::cout<<"2. Search by keyword+ file type\n";
    std::cout<<"3. Export last search result to CSV\n";
    std::cout<<"4. Exit\n";
    std::cout<<"Enter your choice:";
}
int main()
{
    FileSearchEngine fse;
    std::string folderPath;
    std::cout<<"Enter folder path to index files: ";
    std::getline(std::cin,folderPath);

    std::cout<<"Indexing files (multi-threaded)...\n";
    fse.indexFiles(folderPath,4);
    std::cout<<"Indexing complete!\n";

    std::vector<FileInfo>lastResults;
    while(true)
    {
        print();
        int choice;
        std::cin>>choice;
        std::cin.ignore();

        if(choice==4)
        {
            break;
        }
        std::string keyword,fileType;
        if(choice==1||choice==2)
        {
            std::cout<<"Enter keyword to search:";
            std::getline(std::cin,keyword);
        }
        if(choice==2)
        {
            std::cout<<"Enter file type(e.g., .txt, .cpp)or leave empty";
            std::getline(std::cin,fileType);
        }
        if(choice==1||choice==2)
        {
            lastResults=fse.searchFiles(keyword,fileType);
            fse.displayResults(lastResults);
        }
        else if(choice==3)
        {
            fse.exportToCSV(lastResults);
        }
        else{
            std::cout<<"Invalid choice.please try again.\n";
        }
    }
    std::cout<<"Exiting.Goodbye!\n";
    return 0;
}