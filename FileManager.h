#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include "ComplaintManager.h"

using namespace std;

class FileManager
{
public:

    // Save all complaints into a file
    void saveComplaints(const ComplaintManager &manager);

    // Load complaints from a file
    void loadComplaints(ComplaintManager &manager);
};

#endif