<?php
/*
 * $Id: error.inc,v 1.2 2003/03/07 15:49:05 dijkstra Exp $
 *
 * Error
 */

function config_error($item, $problem) { /* called for setup.inc problems */
    print("\xa\xa".'<b>check setup.inc: $symbol["'.$item.'"] '. $problem);
    exit(1);
}
function runtime_error($problem) { /* called for http arg errors */
    print("\xa\xa<b>".$problem.'</b>');
    exit(1);
}
?>
