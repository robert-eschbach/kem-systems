# Makefile fuer cosy
# quick & dirty (5 Min, ls -1, sed & emacs ;-)
# Bernd Loechner, 20.11.96

#CC = apcc
#CFLAGS = -O5 -XT=ss20/712

CC = gcc
CFLAGS = -ggdb -O2 -g -pipe 

# Sun compiler

#CC = cc
#CFLAGS = -xO4
# fuer Schalmei:
#CFLAGS+= -xtarget=ultra1/170
# fuer celesta/xylophon
#CFLAGS+= -xtarget=ss20/712
# fuer Profiling mit tcov:
#CFLAGS+= -xprofile=tcov 

SOURCES = \
ableitung.c\
ableitung.inc\
criteria.c\
criteria.inc\
critwords.c\
critwords.inc\
dekl.inc\
faktor.c\
faktor.inc\
handle_tietze.c\
handle_tietze.inc\
hauptprogramm.c\
help.c\
help.inc\
hypo_gen.c\
hypo_gen.inc\
inout.c\
inout.inc\
ip_handling.c\
ip_handling.inc\
knuthbend.c\
kommando.c\
kommando.inc\
multimat.c\
multimat.inc\
normalf.c\
normalf.inc\
oberfl.c\
oberfl.inc\
orderings.c\
orderings.inc\
overlap.c\
overlap.inc\
p2c.h\
p2clib.c\
p2clib.inc\
prakt.c\
prakt.inc\
service.c\
service.inc\
speicher.c\
speicher.inc\
zeigen.c\
zeigen.inc\
zkette.c\
zkette.inc\

OBJECTS = \
ableitung.o\
criteria.o\
critwords.o\
faktor.o\
handle_tietze.o\
hauptprogramm.o\
help.o\
hypo_gen.o\
inout.o\
ip_handling.o\
knuthbend.o\
kommando.o\
multimat.o\
normalf.o\
oberfl.o\
orderings.o\
overlap.o\
p2clib.o\
prakt.o\
service.o\
speicher.o\
zeigen.o\
zkette.o\

cosy: $(OBJECTS)
	$(CC) $(CFLAGS) -o cosy $(OBJECTS) -lc -lm

clean:
	rm -f $(OBJECTS) cosy

#-include make.dep
# /usr/include/sys/cdefs.h
