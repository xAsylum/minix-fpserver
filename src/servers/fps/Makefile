# Makefile for Data Store Server (DS)
PROG=	fps
SRCS=	main.c watch.c messages.c

DPADD+=	${LIBSYS}
LDADD+=	-lsys

MAN=

BINDIR?= /usr/sbin
FILES=fps.conf
FILESNAME=fps
FILESDIR= /etc/system.conf.d

.include <minix.bootprog.mk>
