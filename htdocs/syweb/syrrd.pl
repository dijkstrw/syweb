#!/usr/bin/perl
#
# $Id: syrrd.pl,v 1.2 2003/03/07 15:49:05 dijkstra Exp $
#
# Listen to a fifo for rrdtool commands

my %conf = 
    ('rrdtool'     => '/usr/local/bin/rrdtool',
     'fifo'        => '/var/www/symon/syrrd-fifo',
     'chroot_tree' => '/symon',
     'real_tree'   => '/var/www/symon',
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

    # translate all file requests from chrooted into real
    $s =~ s/\/symon/\/var\/www\/symon/g;
#    $s =~ s/\$conf{'host_tree'}\//\$conf{'real_tree'}\//g;
    print $s;

    system $conf{'rrdtool'}." ".$s;
}
    

# listen for commands

# execute
