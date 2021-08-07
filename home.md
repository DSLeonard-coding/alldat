alldat Histogram data class utilities for reading, writing, and manipulating and converting data and metadata from/to ORTEC data files and root (at present).  

Copyright 2015 Doug Leonard, IBS all rights reserved.   
Licensed under lgpl v2.1 only.  

[[_TOC_]]

## Overview

The liballdat library and the derived alldat, histstats, and roisum utilities provide functionality for reading, writing, converting, and manipulating histograms and associated metadata in many formats, including transfer of ORTEC-file calibration constants to root histograms and support for standardized but extendable meta-data i/o in root histogram files. liballdat presently provides histogram i/o functionality for the gdfit spectral fitter.  

The main functionality of alldat is defined in liballdat.cpp, with the corresponding C++ class interface defined in alldat.h and the main executable toolkit provided by the alldat program.  

It's easier to describe the core library features before the executables, but skip to the utilities section for command line functionality.  

## Data formats

Presently liballdat and alldat can write to ORTEC .chn and .spe files as well as root files, and can read from all of those as well as from ORTEC .spc files. Writing to .spc files is not planned.  

Files with .spe extension are an ORTEC defined standard, but are actually a simple and flexible two-column asci histogram format suitable for general use.  The standard defines header fields for things like measurement time and start time, but specifies that arbitrary additional header fields are allowed.  (lib)alldat allows for this (ignoring unrecognized fields) and presently makes use of one new field, "$GEN_EVNT:", which can be used to store the number of generated events for MC histogram data normalization (as used in gdfit and related utilities).  

Root reading supports any TH1-based histograms. In fact it's probably not widely known, but all 1-D root histograms can (and should) be type-cast to the TH1 base class after construction, with no change at all in any observable results.  Only the constructors and internal storage differ.  The interface members are not virtual (not different).  

Alldat also creates standardized and extendable metadata format used in storing root files. Again, extra fields are safely ignored, and new fields are easily added to the library in a single initialization defined in alldat::alldat in liballdat.cpp.  


## Alldat and other executable Utilities

Most functionality of the library is showcased in the alldat swiss-army knife command-line utility.

The functionality is explained fairly thoroughly by the help message generated when running it with no arguments:

```
Usage:alldat [OPTIONS]  <infile1>.<ext1> [-a <infile1>.<ext2>] ... [-s <infileN>.<extN>] <outfile>.<ext>  

    .ext's can designate any supported input or output type, presently: .chn, .spe, .spc (input only) or .root

    Options: 
    -a or -s before optional filenames indicates addition or subtraction of spectrum, times and gen_events
         Any number of files can be added or subtracted 
    -h,-histname=<name> , Required for infile.root to specify the histogram name to read
          all TH1-derived root histogram types are supported automatically.
    -l,--livetime=<seconds> manually set livetime of output
    -r,--realtime=<seconds> manually set realtime of output
    -g,--genevents=<seconds> manually set gen_events of output

    Conversion between same format may be useful to unify histogram names,
        to generate the metadata structure, or to manually edit metadata.  
    Conversion from root preserves only one requested histogram (and metadata if found)
    The output root histogram name will always be "spec"
```

It takes an input file or files and produces an output file, performing conversion, addition, subtraction, or manual metadata manipulation in the process.  In the case of adding or subtracting data files, relevant metadata fields, such as live time and gen_events are also added or subtracted.  

Conversion between the same file type can make sense, for metadata manipulation, or, in the case of root, to generate the metadata structures and to standardize the histogram naming.  Root input reads only a single histogram provided by the -h option.  The output histogram is always named "spec" and the output file always contains the alldat metadata structure with default values. (Maybe in the future intput will attempt to read "spec" if no name is provided).  


### roisum    

This executable utility sums sums the counts in an input file ina a region of interest read from sumbin.txt if it exists.  The output is written to screen.  This is easily scriptable.  For example you could use alldat to subtract off cumulative data saves and roisum to generate count rates for each interval.  Some scripts are provided as examples/inspiration, but may not be in working order or may have some hard-coded directory names requiring editing.  These are not maintained and are provided only as potentially useful templates.

### histstats  

This simple tool just print information about the file and its metadata.  It's useful obviously to inspect files and before using the manual metadata manipulation functions of alldat.


## liballdat  

liballdat provides the underlying class with methods to read and writes histogram data and metadata from any supported file or files, converting between data formats as needed or on demand.  Metadata is stored in class members, accessed directly (probably a mistake, and may change once it's already a pain to do so), and is self-documented in the alldat.h header.  

The flexread() and flexwrite() are the primary methods, which automatically determine file type from the names stored in infilename and outfilename, and read or write the data respectively.  For reading root files the member string histname should also be provided, although for writing the name "spec" is always used.  

The += and -= operators are defined and operate on whole class objects to add and subtract entire data files including their metadata. 

Data and time conversion methods are provided and are generally called by the readers to fill all supported formats.

**alldat.h** Defines a data class for holding ORTEC or similar spectral data, especially from HPGE detectors.  

**liballdat.cpp** Defines file readers writers and type conversions.  In particular alldat::alldat also defines the layout of the root metadata TTree stored with the histogram.  This may be moved to the header in the future as it relates to data structure.
     
In particular the alldat::flexread() function can read any supported file extension.  

**fileio.cpp** used for reading file into a memory block.  

## Compiling

**Requirements**:
* Gnu make, 
* bash (used by Makefile but probably easily modified for sh)
* ROOT analysis framework from cern, tested with 6.22.02
* Tested on Ubuntu 20.04 and centos7

If ROOT is installed in a normal way and your ROOTSYS (or ROOT_PATH) environment variable is defined correctly, then the library and utilities can be compiled simply by typing
```
make
```
from the alldat directory.  As usual
```
make clean
```
Will force removal of any stale build files, but this should not normally be required as the Makefile should trigger updates when needed.

The executables will be placed in bin/ and the library in lib.

## Using the library in your code 

The simplest way to get started is to modify roisum.cpp and recompile.  Now you have your own code.  Obviously it's better to rename it to mycode.cpp and add a mycode entry in the EXE =  line of the makefile.  For builds from an independent project directory, well it's up to you to know how to link libraries and set include paths, but everything is fairly standard with the header linked in include.  Sorry, no cmake for now. I see no point in entering the same information at a definitively less-transparent level for a small project like this, but we'll see.

The class interface is generally simple to use as

```
#include <alldat.h>
...
alldat mydat;
mydat.infilename="myfile.spc";
mydat.flexread();
mydat.prints_summary();
```

The roisum.cpp and also alldat.cpp serve as good examples of how to use the alldat class in a code.  Between them most of the basic functionality is used including manipulation of the data and metadata.  Direct random access data manipulation is probably not demonstrated, but should be fairly clear from the alldat.h header file.


## Pre-buit executables..

[Executables](https://drive.google.com/drive/folders/1Ya_g3xcRr6t-PYB-OhRZ11BirgC3TAcS)

These were built on ubuntu 20.04, built against root 6.22.02, compiled with C++11 standard.  The likelihood that they link and work on your system is questionable,  and they're just provided as-is in case maybe they do.  Good luck.  If not, you should really just compile.










