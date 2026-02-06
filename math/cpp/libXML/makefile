CC=g++

LIB=
CFLAGS=-fPIC -Wall -g -std=c++17

LIBNAME=libXML.so
EXENAME=

my_home=$(HOME)
DIR=$(my_home)/cpp

INCLUDE=-I./include 		\
		-I$(DIR)/Utils

xml=$(DIR)/libXML/source/xml.cpp
parser=$(DIR)/libXML/source/parser.cpp
util=$(DIR)/Utils/Utils.cpp
field=$(DIR)/Utils/field.cpp

SRCFILES=$(xml) $(parser) $(util) $(field)

lib : $(SRCFILES)
	   $(CC) $(CFLAGS) $(INCLUDE) $(SRCFILES) -Wno-deprecated -shared -Wl,-soname, -o $(my_home)/lib/$(LIBNAME)


clean:
	@echo PULIZIA DEL SISTEMA
	rm -f *.o *~ Log.txt

install:
	ln -s $(my_home)/lib/$(LIBNAME)	/usr/local/lib
 

