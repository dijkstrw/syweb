# $Id: Makefile,v 1.8 2007/10/29 14:59:59 dijkstra Exp $

V= 0.56

dist:
	@workdir=`basename ${.CURDIR}`; \
	cd ports/syweb; \
	rm -f distinfo; \
	${MAKE} clean; \
	cd ../../..; \
	echo Exporting openbsd-ports-syweb-${V}.tar.gz; \
	find $${workdir} -type f -print | egrep -v 'CVS|#|~'| \
		tar -czvf /tmp/syweb-${V}.tar.gz -I -; \
	cp /tmp/syweb-${V}.tar.gz /usr/ports/distfiles/; \
	cd $${workdir}/ports/syweb; \
	${MAKE} makesum; \
	chown dijkstra.dijkstra distinfo; \
	cd ..; \
	find syweb -type f -print | egrep -v 'CVS' | \
		tar -czvf /tmp/openbsd-ports-syweb-${V}.tar.gz -I -; \
	cd ../..
