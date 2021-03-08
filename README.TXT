

alldat data class utilities for reading, writing, and manipulating ORTEC data files.
Copyright 2015 Doug Leonard, IBS, all rights reserved.


alldat.h Defines a data class for holding ORTEC or similar spectral data, especially from HPGE detectors
liballdat.cpp Defines file readers writers and type conversions.
     IN particular the alldat::flexread() function can read any supported file extension.

fileio.cpp used for reading file into a memory block.

Supporeted files types for reading:
  .chn .Spc .root
  (alldat::histname must be specified for reading root files)

Supported file types for writing:
  .chn .root

Recents updates:
Now reads chn files, and reads and write root files. and flexread() and flexwrite() auto detects file extension.

Operator += and -+ now defined for adding and subtracting two files.

Several executables perform conversions and manipulations.
Type the name with no arguments for usage:

alldat   reads any file or files, sums and/or subtracts them and outputs to any supported type.
         Can be used to convert from root to root to unify histogram names to the default (only specified histogram is kept).

Usage:add2chn [OPTIONS] input1.ext [+input2.ext] ... [-inputN] .... output.ext

    Options: 
    -h,-histname=<name> , Required for infile.root to specify histogram name to read
    -l,--livetime=<seconds> manually set livetime of output
    -r,--realtime=<seconds> manually set realtime of output
    -g,--genevents=<seconds> manually set gen_events of output

    Filenames can be any type with input or output support respectively: .chn, .spc
    + or - before optional filenames indicates summation or subtraction of spectrum and times
    Conversion fromm .root to .root may be useful to unify histogram names, to the default
       ... or to generate the metadata structure.



roisum   sums spectrum in input file using ROI from sumbin.txt if it exists.

histstats:  just print information about the file and its metadata.

to compile:
edit ../setup.csh and do:
  source ../setup.csh
  make


