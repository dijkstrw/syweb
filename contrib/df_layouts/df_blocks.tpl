graph template='
-v blocks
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
CDEF:Bavail=blocks,free,avail,-,-
CDEF:Bused=blocks,free,-
COMMENT:                  min        avg        max        last\n
LINE1:nodata#FF0000
LINE2:blocks#FF0000:total
GPRINT:blocks:MIN:       %4.1lf %s
GPRINT:blocks:AVERAGE: %4.1lf %s
GPRINT:blocks:MAX: %4.1lf %s
GPRINT:blocks:LAST: %4.1lf %s\n
LINE1:Bavail#55FF55:avail
GPRINT:Bavail:MIN:        %4.1lf %s
GPRINT:Bavail:AVERAGE: %4.1lf %s
GPRINT:Bavail:MAX: %4.1lf %s
GPRINT:Bavail:LAST: %4.1lf %s\n
AREA:Bused#D0D0FF:used
GPRINT:Bused:MIN:         %4.1lf %s
GPRINT:Bused:AVERAGE: %4.1lf %s
GPRINT:Bused:MAX: %4.1lf %s
GPRINT:Bused:LAST: %4.1lf %s\n
';

