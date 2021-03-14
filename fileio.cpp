//fileio.cc dleonard 2015,

// Copyright (C) 2015 Doug Leonard
//
//Distributed under LGPLv2.1 (and not later versions):
//
//This library is free software; you can redistribute it and/or
//modify it under the terms of the GNU Lesser General Public
//License as published by the Free Software Foundation; either
//version 2.1 of the License.

//This library is distributed in the hope that it will be useful,
//but WITHOUT ANY WARRANTY; without even the implied warranty of
//MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
//Lesser General Public License for more details.

//You should have received a copy of the GNU Lesser General Public
//License along with this library; if not, write to the Free Software
//Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <memory>
using namespace std;

/*
   Purpose: Read entire contents of file into memory
   Arguments:  infilename: name of file to be read
   Returns a unique_ptr that will be autodeleted when out of scope.
*/
unique_ptr<char []> readbinfile(std::string infilename)
{
    unique_ptr<char []> memblock;
    streampos size;
    ifstream file {infilename.c_str(), ios::in|ios::binary|ios::ate};
    if (file.is_open()) {
        size = file.tellg();
//    memblock = malloc(size+1); // alternative
        memblock = unique_ptr <char []> {new char[(size_t)size+(size_t)1]};
        file.seekg (0, ios::beg);
        file.read (memblock.get(), size);
        file.close();
        cout << "\nFile " << infilename << " read to memory.\n";
        // This is not an object member function, so need to "move" memory ownership to caller.
        return move(memblock);
    } else {
        cout << "\n Unable to open file" << infilename << '\n';
        return std::unique_ptr<char []>(nullptr);
    }
}
