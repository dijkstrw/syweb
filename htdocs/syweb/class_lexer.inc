<?php
/* $Id: class_lexer.inc,v 1.4 2003/07/26 15:43:27 dijkstra Exp $ */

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
	$this->keywordchrs = '/ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.';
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

	runtime_error("parse error: $this->filename : $lineno : $errorstring ($this->token)");
    }

    function unget_chr($ch) {
	$this->unget[] = $ch;
    }

    function unget($token) {
	$items = preg_split('//', $token, -1, PREG_SPLIT_NO_EMPTY);
	foreach ($items as $k => $item) {
	    $this->unget_chr($item);
	}
    }

    function _get_chr() {
	if ($this->eof) {
	    runtime_error('internal: trying to get_chr while eof has been signalled');
	}
	if (count($this->unget)) {
	    return array_shift($this->unget);
	}
	$item = '';
	while ($item == '') {
	    if (count($this->lineitems) == 0) {
		$this->_get_next_line();
		if ($this->eof) {
		    return;
		}
	    }
	    $item = array_shift($this->lineitems);
	}
	return $item;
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
	global $symon;

	$token = $this->_next_token();

	if (isset($symon['lexer_debug'])) {
	    $this->_display();
	}

	return $token;
    }

    function _next_token() {
	if ($this->eof) {
	    runtime_error('internal: trying next_token while eof has been signalled');
	}

	$this->token = '';
	$ch = $this->_get_chr();

	while ($this->eof || !(strpos(" \t\r\n#", $ch) === FALSE)) {
	    if ($ch == '#') {
		$this->_get_next_line();
		continue;
	    }
	    if ($this->eof) {
		return;
	    }
	    $ch = $this->_get_chr();
	}

	if ($this->eof) {
	    $this->token = '';
	    return $this->token;
	}

	if ($ch == '"') {
	    $this->token = $this->_get_quoted_string('"');
	    return $this->token;
	}
	if ($ch == "'") {
	    $this->token = $this->_get_quoted_string("'");
	    return $this->token;
	}
	if (!(strpos($this->keywordchrs, $ch) === FALSE)) {
	    $this->token = '';
	    while (!(strpos($this->keywordchrs, $ch) === FALSE) || $this->eof) {
		$this->token .= $ch;
		$ch = $this->_get_chr();
	    }
	    if (!$this->eof) {
		$this->unget_chr($ch);
	    }
	    return $this->token;
	}
	$this->token = $ch;
	return $this->token;
    }

    function _get_quoted_string($quote) {

	$start_lineno = $this->lineno;
	$this->token = '';
	$delimited = 0;

	$ch = $this->_get_chr();
	while ($delimited == 0 && $ch != $quote) {
	    if ($ch == "\\") {
		$delimited = 1;
		$ch = $this->_get_chr();
		if ($this->eof) {
		    $this->parse_error("starting $quote without closing $quote", $start_lineno);
		    return;
		}
	    } else {
		$delimited = 0;
	    }
	    $this->token .= $ch;
	    $ch = $this->_get_chr();
	    if ($this->eof) {
		$this->parse_error("starting $quote without closing $quote", $start_lineno);
		return;
	    }
	}
	return $this->token;
    }

    function is_eof() {
	return $this->eof;
    }

    function _display() {
	print "<pre>\xa -- token = $this->token";
	print "\xa lexing $this->filename:$this->lineno";
	print "\xa line = $this->line";
	print "\xa items = ";
	if (count($this->lineitems)) {
	    foreach ($this->lineitems as $k => $item) {
		print $item. '|';
	    }
	}
	print "\xa unget = ";
	if (count($this->unget) > 0) {
	    foreach ($this->unget as $item) {
		print $item. '|';
	    }
	}
	print "\xa eof = $this->eof </pre>";
    }

    function _test() {
	global $symon;

	$this->load('hifn_test.layout');
	while(!$this->eof) {
	    $token = $this->next_token();
	}
    }
}
?>
