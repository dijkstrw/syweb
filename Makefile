# $Id: Makefile,v 1.2 2004/02/13 16:54:49 dijkstra Exp $

V= 0.4

dist:
	@workdir=`basename ${.CURDIR}`; \
	cd ports/syweb; \
	rm -f distinfo; \
	${MAKE} clean; \
	cd ../../..; \
	echo Exporting syweb-${V}.tar.gz; \
	find $${workdir} -type f -print | egrep -v 'CVS|#|~'| \
		tar -czvf /tmp/syweb-${V}.tar.gz -I -; \
	cp /tmp/syweb-${V}.tar.gz /usr/ports/distfiles/; \
	cd $${workdir}/ports/syweb; \
	${MAKE} makesum; \
	chown dijkstra.dijkstra distinfo; \
	cd ..; \
	find syweb -type f -print | egrep -v 'CVS' | \
		tar -czvf /tmp/ports-syweb-${V}.tar.gz -I -; \
	cd ../..
