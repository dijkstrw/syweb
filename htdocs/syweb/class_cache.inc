<?php
/* $Id: class_cache.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 *
 * This class provides a filesystem cache. Cache entries can be requested and
 * are dated at the time of the request.
 *
 * The current implementation gets the date once at class creation. All files
 * in the cache are evaluated on class creation and are deleted if eligable.
 */
require_once("setup.inc");
require_once("error.inc");

class Cache {
    var $db;
    var $timestamp;

    function Cache() { /* variadric */
	global $symon;

	/* get options if any */
	$maxargs = func_num_args();
	if ($maxargs >= 1) {
	    $opt = func_get_arg(0);
	} else {
	    $opt["flush"] = 1;
	}
	/* check inputs */
	if (!isset($symon["cache_duration"])) {
		config_error("cache_duration", "is not set");
		return 0;
	}
	if (!isset($symon["cache_dir"])) {
		config_error("cache_dir", "is not set");
		return 0;
	} 	    
	if (!is_dir($symon["cache_dir"])) {
		config_error("cache_dir", "does not point to a directory");
		return 0;
	}
	if (!isset($symon["cache_link"])) {
		config_error("cache_link", "is not set");
	    return 0;
	}

	return $this->_load($opt);
    }
    /* load the cache from disk */
    function _load($opt) {
	global $symon;

	/* get timestamp */
	$ts = time();
	$this->timestamp = $ts - ($ts % $symon["cache_duration"]);
	
	/* get all files */
	$dir = dir($symon["cache_dir"]);
	while ($file = $dir->read()) {
	    if ($file == '.' || $file == '..') {
		continue;
	    }
	    if (!is_file($symon["cache_dir"].'/'.$file)) {
		runtime_error("'".$file."' is not a cache file");
		return 0;
	    }
	    if (preg_match("/^([0-9]+)_([0-9a-f]+\.[a-z]+)$/i", $file, $match)) {
		if ($this->timestamp <= $match[1]) {
		    $this->db[$match[2]] = $file;
		} else {
		    /* file is stale, remove it */
		    if (!(is_array($opt) && isset($opt["keepstale"]))) {
			unlink($symon["cache_dir"].'/'.$file);
		    }
		}
	    } else {
		runtime_error("'".$file."' is not a cache file");
		return 0;
	    }
	}
    }

    function _display() {
	if (is_array($this->db)) {
	    foreach($this->db as $key => $value) {
		print "\xa ".$key.'='.$value;
	    }
	}
    }

    function _getcache() {
	return $this->db;
    }

    function _getkey($filename) {
	return $this->timestamp . '_' . $filename;
    }

    function iscached($filename) {
	return isset($this->db[$filename]);
    }

    /* insert a new entry to be cached and generate a key */
    function insert($filename) { /* variadric */
	$args = normalise_filename($filename);
	$maxargs = func_num_args();
	$arg_list = func_get_args();
	for ($i = 1; $i < $maxargs; $i++) {
	    if (is_array($arg_list[$i])) {
		$args .= join($arg_list[$i]);
	    } elseif (is_scalar($arg_list[$i])) {
		$args .= $arg_list[$i];
	    } else {
		runtime_error('cache: wrong type of argument '.gettype($arg_list[$i]) .' in "insert"');
	    }
	}
	$cachefile = md5($args) . '.' . get_extension($filename);
	$this->db[$filename] = $this->_getkey($cachefile);
    }

    /* add an entry to be cached and provide the key */
    function add($filename) {
	$this->db[$filename] = $this->_getkey($filename);
    }
    /* get a unix filename to the cached file */
    function getfile($filename) {
	global $symon;

	if ($this->iscached($filename)) {
	    return $symon["cache_dir"].'/'.$this->db[$filename];
	} else {
	    return '';
	}
    }

    /* get a deeplinked url to the cached file */
    function getdeeplink($filename) {
	global $symon;

	if (!$this->iscached($filename)) {
	    runtime_error('requested link to uncached entity "'.$filename.'"');
	    return 0;
	}

	return $symon["cache_link"].'/'.$this->db[$filename];
    }

    /* get a 'link' that can be used in subsequent Cache calls */
    function getlink($filename) {
	global $symon;

	if (!$this->iscached($filename)) {
	    runtime_error('requested link to uncached entity "'.$filename.'"');
	    return 0;
	}

	if (preg_match("/^[0-9]+_(.+)$/", $this->db[$filename], $match)) {
	    return $match[1];
	} else {
	    runtime_error("cache: cannot match cached key");
	}
    }

    function expire($filename) {
	if (!$this->iscached($filename)) {
	    return 0;
	}
	
	$file = $this->getfile($filename);

	if (is_file($file)) {
	    unlink($file);
	}
	
	unset($this->db[$filename]);
    }
}

?>