# $OpenBSD: Makefile,v 1.7 2003/03/31 22:13:51 dhartmei Exp $

COMMENT=		"web frontend to symon"
V=			0.51
DISTNAME=		syweb-${V}
CATEGORIES=		sysutils

HOMEPAGE=		http://www.xs4all.nl/~wpd/symon
MAINTAINER=		Willem Dijkstra <wpd@xs4all.nl>

# BSD
PERMIT_PACKAGE_CDROM=	Yes
PERMIT_PACKAGE_FTP=	Yes
PERMIT_DISTFILES_CDROM=	Yes
PERMIT_DISTFILES_FTP=	Yes

MASTER_SITES=		${HOMEPAGE}/philes/

NO_REGRESS=		Yes
NO_BUILD=		Yes

.if !defined(CMDPREFIX)
PREFIX?=		${LOCALBASE}
CMDPREFIX:=		${PREFIX}/share/syweb
.endif
MAKE_ENV+=		CMDPREFIX='${CMDPREFIX}'
PREFIX=			/var/www
SUBST_VARS=		V CMDPREFIX

RUN_DEPENDS=		:rrdtool-*:net/rrdtool \
			:php4-core->4.2.3:www/php4/core

do-install:
	${TAR} -C ${WRKDIR}/syweb -cpf - htdocs symon | \
		${TAR} -C ${PREFIX} -xpf -
	echo aap is ${CMDPREFIX}
	${INSTALL_DATA_DIR} ${CMDPREFIX}
	${INSTALL_SCRIPT} ${WRKDIR}/syweb/install_rrdtool.sh ${CMDPREFIX}

.include <bsd.port.mk>
