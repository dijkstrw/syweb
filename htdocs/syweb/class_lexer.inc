<?php
/* $Id: class_lexer.inc,v 1.1 2003/07/13 14:52:28 dijkstra Exp $ */

require_once('class_vars.inc');

require_once('error.inc');
require_once('tools.inc');
require_once('setup.inc');

class Lexer {
    var $filename;
    var $lineno;
    var $lineitems;
    var $line;
    var $buffer;
    var $token;
    var $unget;
    var $keywordchrs;
    
    function Lexer() {
	$this->filename = '';
	$this->lineno = 0;
	$this->buffer = array();
	$this->line = array();
	$this->eof = 0;
	$this->token = '';
	$this->unget = array();
	$this->keywordchrs = '/ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_';
    }

    function load($filename = '') {
	global $symon;

	if ($filename == '') {
	    runtime_error('layout parser: no file to load');
	}
	$filename = normalise_filename($filename);
	$filename = $symon['layout_dir'].'/'.normalise_filename($filename).'.layout';
	$this->filename = $filename;
	$buffer = load($filename);
	$this->buffer = preg_split("/\n/", $buffer);
    }
    
    function parse_error($errorstring, $lineno = 0) {
	if ($lineno == 0) {
	    $lineno = $this->lineno;
	}

	runtime_error("parse error: $this->filename : $lineno : $errorstring");
    }

    function _unget_chr($ch) {
	$this->unget[] = $ch;
    }

    function _get_chr() {
	if ($this->eof) {
	    runtime_error('internal: trying to get_chr while eof has been signalled');
	}
	if (count($this->unget)) {
	    return array_shift($this->unget);
	}
	if (count($this->lineitems) == 0) {
	    $this->_get_next_line();
	    if ($this->eof) {
		return;
	    }
	}
	return array_shift($this->lineitems);
    }

    function _get_next_line() {
	if ($this->eof) {
	    runtime_error('internal: trying to get_next_line while eof has been signalled');
	}
	if (count($this->buffer) == 0) {
	    $this->eof = 1;
	    return;
	}
	$this->line = array_shift($this->buffer);
	$this->lineno += 1;
	$this->lineitems = preg_split('//', $this->line, -1, PREG_SPLIT_NO_EMPTY);
    }

    function next_token() {
	if ($this->eof) {
	    runtime_error('internal: trying next_token while eof has been signalled');
	}

	$ch = $this->_get_chr();
	while ($this->eof || !(strpos(" \t\r\n#", $ch) === FALSE)) {
	    if ($ch == '#') {
		$this->_get_next_line();
		continue;
	    }
	    $ch = $this->_get_chr();
	}

	if ($this->eof) {
	    return;
	}

	if ($ch == '"') {
	    return $this->_get_quoted_string('"');
	}
	if ($ch == "'") {
	    return $this->_get_quoted_string("'");
	}
	if (!strpos($this->keywordchrs, $ch) === FALSE) {
	    $this->token = '';
	    while (!(strpos($this->keywordchrs, $ch) === FALSE) || $this->eof) {
		$this->token .= $ch;
		$ch = $this->_get_chr();
	    }
	    if (!$this->eof) {
		$this->_unget_chr($ch);
	    }
	    return $this->token;
	}
	return $ch;
    }

    function _get_quoted_string($quote) {

	$start_lineno = $this->lineno;
	$this->token = '';
	$delimited = 0;

	$ch = $this->_get_chr();
	while ($delimited == 0 && $ch != $quote) {
	    $this->token .= $ch;
	    $delimited = 0;
	    $ch = $this->_get_chr();
	    if ($this->eof) {
		$this->parse_error("starting $quote without closing $quote", $start_lineno);
		return;
	    }
	    if ($ch == "\\") {
		$delimited = 1;
	    }
	}
	return $this->token;
    }

    function is_eof() {
	return $this->eof;
    }

    function parse() {	
    }
	
    function _test() {
	$this->load('hifn_test.layout');
	while(!$this->eof) {
	    $token = $this->next_token();
	    print "\xa token='$token'";
	}
    }
}
?>
