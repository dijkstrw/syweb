# $Id: Makefile,v 1.5 2005/02/16 20:22:05 dijkstra Exp $

V= 0.51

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
