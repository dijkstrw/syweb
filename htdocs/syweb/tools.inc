<?php
/* $Id: tools.inc,v 1.3 2003/06/19 06:20:59 dijkstra Exp $
 * 
 * Misc. helper functions
 */
require_once("setup.inc");

function hash2cmdline(&$args) {
    reset($args);
    $cmdline = '';

    foreach($args as $key => $value) {
	$cmdline .= " ".escapeshellarg($value);
    }

    return $cmdline;
}

function get_extension($filename) {
    preg_match("/\.([^\.]+)$/", $filename, $match);
    if (isset($match[1])) {
	return $match[1];
    } else {
	return '';
    }
}

function normalise_filename($filename) {
    /* remove basename and trailing extension from filename */
    $filename = basename($filename);
    if (preg_match("/^([^\.]+)/", $filename, $match)) {
	$filename = $match[1];
    }
    /* remove all but lowercase and digits */
    $filename = preg_replace("/[^a-z0-9_]/", '', $filename);
    
    return $filename;
}

function save($filename, &$data) {
    $fh = fopen($filename, 'w');
	
    if (!$fh) {
	runtime_error('tools: cannot open file "'.$filename.'" for writing');
	return 0;
    }

    if (is_array($data)) {
	$mydata = join("\xa", $data);
    } else {
	$mydata = $data;
    }

    $result = fwrite($fh, $mydata);
    
    fflush($fh);
    fclose($fh);

    return $result;
}

function load($filename) {
    global $symon;

    $fh = fopen($filename, 'r');
	
    if (!$fh) {
	runtime_error('tools: cannot open file "'.$filename.'" for reading');
	return 0;
    }

    $data = fread($fh, $symon['loadbuffer']);

    fclose($fh);

    return $data;
}

function getformdefault($name) {
    global $symon;

    if (!isset($symon['defaults'][$name]['default'])) {
	runtime_error('session: unknown variable "'.$name.'" requested');
    }

    $value = $symon['defaults'][$name]['default'];
    
    return $value;
}

function getformconstrained($name, $value) {
    global $symon;

    if (!isset($symon['defaults'][$name])) {
	runtime_error('session: unknown variable "'.$name.'" requested');
    }

    switch ($symon['defaults'][$name]['type']) {
    case 'named':
	if (!isset($symon['defaults'][$name]['namedvalues'][$value])) {
	    $value = getformdefault($name);
	}
	break;
    case 'integer':
	if ($value < $symon['defaults'][$name]['bounds']['min'] || 
	    $value > $symon['defaults'][$name]['bounds']['max']) {
	    $value = getformdefault($name);
	}
	break;
    default:
	runtime_error('session: unknown variable type "'.$symon['defaults'][$name]['type'].'" requested');
	break;
    }

    return $value;
}
?>
