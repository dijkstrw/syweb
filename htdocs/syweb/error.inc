<?php
/*
 * $Id: error.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 *
 * Error
 */

function config_error($item, $problem) { /* called for setup.inc problems */
    trigger_error('check setup.inc: $symbol["'.$item.'"] '. $problem, E_USER_ERROR);
}
function runtime_error($problem) { /* called for http arg errors */
    trigger_error($problem, E_USER_ERROR);
}
?>