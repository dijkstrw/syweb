graph template='
-v Bytes
-b 1024
-t __HOST__: __TITLE__ (/dev/__PART__)
-w %width%
-h %heigth%
-s %start%
-e %end%
DEF:blocks=%rrd_dir%/df___RRD__.rrd:blocks:AVERAGE
DEF:free=%rrd_dir%/df___RRD__.rrd:bfree:AVERAGE
DEF:avail=%rrd_dir%/df___RRD__.rrd:bavail:AVERAGE
CDEF:nodata=blocks,UN,0,*
CDEF:Bblocks=blocks,__BS__,*
CDEF:Bavail=blocks,free,avail,-,-,__BS__,*
CDEF:Bused=blocks,free,-,__BS__,*
COMMENT:                  min        avg        max        last\n
LINE1:nodata#FF0000
LINE2:Bblocks#FF0000:total
GPRINT:Bblocks:MIN:       %4.1lf %sB
GPRINT:Bblocks:AVERAGE:%4.1lf %sB
GPRINT:Bblocks:MAX:%4.1lf %sB
GPRINT:Bblocks:LAST:%4.1lf %sB\n
LINE1:Bavail#55FF55:avail
GPRINT:Bavail:MIN:        %4.1lf %sB
GPRINT:Bavail:AVERAGE:%4.1lf %sB
GPRINT:Bavail:MAX:%4.1lf %sB
GPRINT:Bavail:LAST:%4.1lf %sB\n
AREA:Bused#D0D0FF:used
GPRINT:Bused:MIN:         %4.1lf %sB
GPRINT:Bused:AVERAGE:%4.1lf %sB
GPRINT:Bused:MAX:%4.1lf %sB
GPRINT:Bused:LAST:%4.1lf %sB\n
';

