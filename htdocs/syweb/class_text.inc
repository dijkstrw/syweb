<?php
/* $Id: class_text.inc,v 1.2 2003/08/01 14:43:14 dijkstra Exp $ */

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
	print "<pre>";
	print "\xa text \"".$this->text."\";";
	print "</pre>";
    }

    function _test() {
	$this->_display();
    }

}
    
?>
