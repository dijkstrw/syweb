<?php
/* $Id: class_vars.inc,v 1.6 2003/08/01 21:47:30 dijkstra Exp $ */

/* 
 * Vars class
 * - provide a repository of user variables
 * - read and write the repository to a single line string
 * - merge two repositories
 */
require_once("error.inc");
require_once("tools.inc");


$chr2html = array(
    "\xa" => '&#10;',
    '|' => '&#124;', 
    '=' => '&#61;',
    '&' => '&#38;',
    ';' => '&#59;');
$html2chr = array_flip($chr2html);

class Vars {
    var $vars;
	
    function Vars($frozen="") {
	unset($this->vars);
	if ($frozen != "") {
	    $this->inject($frozen);
	} else {
	    $this->vars = array();
	}
    }

    function tostring() {
	global $chr2html;

	reset($this->vars);
	list($k, $v) = each($this->vars);
	$r = strtr($k, $chr2html).'="'.
		strtr($v, $chr2html).'"';

	while (list($k, $v) = each($this->vars)) {
	    $r .= ', '.strtr($k, $chr2html).'="'.
		strtr($v, $chr2html).'"';
	}
	return $r;
    }

    function merge($a, $b) {
	if (isset($a->vars)) {
	    if (isset($b->vars)) {
		$this->vars = array_merge($a->vars, $b->vars);
	    } else {
		$this->vars = $a->vars;
	    }
	} else {
	    $this->vars = $b->vars;
	}
    }

    function addvars($a) {
	if (isset($a->vars)) {
	    $b = $this->vars;
	    $this->vars = array_merge($b, $a->vars);
	}
    }

    function get($n) {
	return $this->vars[$n];
    }

    function set($n, $v) {
	$this->vars[$n] = $v;
    }

    function defp($k) {
	return isset($this->vars[$k]);
    }

    function _display() {
	print "\xa vars=";
	if (is_array($this->vars)) {
	    foreach ($this->vars as $key => $value) {
		print "\xa  ".$key.'='.$value;
	    }
	}
    }
}
?>
