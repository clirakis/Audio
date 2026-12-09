##################################################################
#
#	Makefile for Accelerometer using gcc on Linux. 
#
#
#	Modified	by	Reason
# 	--------	--	------
#	28-Feb-25       CBL     Original
#       07-Dec-26	CBL     Running in CBL enviroment. 
#
# dependencies
# libconfig++
# fftw
# hdf5
#
######################################################################
# Machine specific stuff
#
#
TARGET = Accelerometer
# Compilier defs.
#
CC  = gcc
CPP = g++
LD  = g++
AR  = ar
ARFLAGS = -r
#
# Other useful defines.
# 
CFLAGS = -g -Wall -O0 -DPOSIX $(INCLUDE) $(DEFINES) 
# LIBPATH defined externally for more stuff if necessary.
#LIBDIR = /opt/local/lib
LIBDIR  = $(HOME)/lib_Linux
LDFLAGS = -L$(LIBDIR) $(LIBPATH) $(LIBS) -lm -lpthread 

#
# Compile time resolution.
#
#INCLUDE = -I/opt/local/include -DMAC
INCLUDE  = -I$(HOME)/common/utility
LIBS =  -lutility -lconfig++ -lportaudio -lfftw3


# Rules to make the object files depend on the sources.
SRC     = 
SRCCPP  = main.cpp AudioLog.cpp Analysis.cpp UserSignals.cpp 

SRCS    = $(SRC) $(SRCCPP)

HEADERS = AudioLog.hh Analysis.hh UserSignals.hh Version.hh \


# Rules to make the object files depend on the sources.
OBJSC   = ${SRC:.c=.o}
OBJSCPP = ${SRCCPP:.cpp=.o}
OBJS    = $(OBJSC) $(OBJSCPP)

.cpp.o:
	$(CPP) $(CFLAGS) -c $<
.c.o:
	$(CC) $(CFLAGS) -c $<

$(TARGET): $(OBJS) 
	$(LD) $(OBJS) $(LDFLAGS) -o $(TARGET)


# When we build all, what do we build?
all:      $(TARGET)

clean:
	\rm -f *.o
	\rm -f *.d
	\rm -f *~
	\rm -f $(TARGET)
