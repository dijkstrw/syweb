<?php
/* $Id: error.inc,v 1.3 2003/07/12 12:01:55 dijkstra Exp $ */

function config_error($item, $problem) {
    print("\xa\xa".'<b>check setup.inc: $symbol["'.$item.'"] '. $problem);
    exit(1);
}
function runtime_error($problem) {
    print("\xa\xa<b>".$problem.'</b>');
    exit(1);
}
?>
