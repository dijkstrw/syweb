#!/usr/bin/perl
#
# $Id: syrrd.pl,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
#
# Listen to a fifo for rrdtool commands

my %conf = (
    'rrdtool' => '/usr/local/bin/rrdtool',
    'fifo'    => '/var/www/symon/syrrd-fifo',
);

while (1) {
    unless (-p $conf{'fifo'}) {
        # remove stale fifo
	unlink $conf{'fifo'};
	print $conf{'fifo'};
	system('/sbin/mknod', $conf{'fifo'}, 'p') 
	    && die 'cannot mknod '.$conf{'fifo'}.": $!";
    }
    
    open(FIFO, "< $conf{'fifo'}") || die 'cannot read fifo!';
    $s = <FIFO>;

    print $s;
    sleep(2);
}
    

# listen for commands

# execute
