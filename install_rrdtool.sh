#!/bin/sh

# $Id: install_rrdtool.sh,v 1.1 2003/06/09 18:20:42 dijkstra Exp $
#
# Script to install rrdtool inside apache chroot

RRD_CMD=/usr/local/bin/rrdtool
PKG_CONTENTS=/var/db/pkg/rrdtool*/+CONTENTS

if [ ! -f ${PKG_CONTENTS} ]; then
    echo rrdtool is not installed - exiting
    exit 0
fi

if [ ! -x ${RRD_CMD} ]; then
    echo cannot find rrdtool - exiting
    exit 0
fi

LIBS=`/usr/bin/ldd "${RRD_CMD}" | tail +2 | awk '{print $3}'`

if [ "${LIBS}x" = x ]; then
    echo cannot determine library dependencies for ${RRD_CMD} - exiting
    exit 0
fi

cd /var/www
mkdir -p bin usr/lib usr/libexec
cp -f $LIBS usr/lib
cp -f ${RRD_CMD} bin
cp -f /usr/libexec/ld.so usr/libexec
cp -f /bin/sh bin/sh
echo rrdtool and libs installed in apache root
exit 1
