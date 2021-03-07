//spc2chn Douglas Leonard, 2015, CUP IBS, all rights reserved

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

#include <fstream>
#include <iostream>
#include <string>
#include <stdlib.h>

#include "alldat.h"


using namespace std;
// Outputs sum of ROI region defined by two integers in submin.txt or entire spectrum if not given.
// accepts all supported input file formats distinguishable by extension, chn and spc when this comment was written.

int main(int argc, char* argv[]) {
  if (argc != 2) {
    cout << argc << "     Usage:roisum  input1"<< endl;
    cout << "Input can be any supported file type ex: chn, spc "<< endl;
    cout << endl;
    exit(1);
  }

  alldat sumdata;

  alldat *data[argc-2]; // 0 is command and last is output name
  cout << "argv: ", argv[1]; argc;
  sumdata.infilename=argv[1];
  sumdata.flexread();
  sumdata.print_summary();


// If no ROI data, calculate full channel sum.
  int lowbin=0, hibin, binsum=0;
  hibin=*sumdata.chnum_ptr;

  ifstream sumROIfile ("sumbin.txt");
  if (sumROIfile.is_open()) {
      sumROIfile >> lowbin;
      sumROIfile >> hibin;
  }
  sumROIfile.close();

// no consistency checks between data sizes here.
// At your own risk!
// Tally ROI sum:
  for (int j=0; j< *sumdata.chnum_ptr; j++) {
        if ( j >= lowbin && j <= hibin) {
         binsum+=*(sumdata.datahist+j);
        }
  }

  sumdata.outfilename=argv[argc-1];
  cout << "ROI: " << lowbin << " : " << hibin << '\n';
  cout << "binsum:  " << binsum << '\n';
}
