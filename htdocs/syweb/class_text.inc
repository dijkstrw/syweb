<?php
/* $Id: class_text.inc,v 1.1 2003/07/26 15:43:44 dijkstra Exp $ */

/*
 * Text class
 * 
 * Layout item that holds text to be printed verbatim
 */
require_once('class_vars.inc');

class Text {
    var $text;

    function Text(&$text) {
	$this->text = $text;
    }
    
    function render() {
	print $this->text;
    }

    function _display() {
	print "\xa text=".htmlspecialchars($this->text);
    }

    function _test() {
	$this->_display();
    }

}
    
?>
