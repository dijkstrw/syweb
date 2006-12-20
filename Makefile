# $Id: Makefile,v 1.7 2006/12/20 20:59:22 dijkstra Exp $

V= 0.55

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
