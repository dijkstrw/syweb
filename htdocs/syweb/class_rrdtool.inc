<?php
/* $Id: class_rrdtool.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $ 
 *
 * This class provides a generic interface to rrdtool. RRDTool can either be
 * available through a php module/extension, or as a command line executable.
 */
require_once('setup.inc');
require_once('error.inc');
 
class RRDTool {
    var $method;
    var $cmdline;
    var $fifo;

    function RRDTool() {
	global $symon;

	$this->method = '';
	
	switch ($symon['rrdtool_usage']) {
	case 'extension':
	    /* determine if rrdtool is available as extension */
	    if (extension_loaded('RRDTool')) {
		return 1;
	    } else {
		config_error('rrdtool_usage', '= extension, but rrdtool.so is not loaded into php');
		return 0;
	    }
	    break;
	case 'cmdline':
	    /* determine if rrdtool command can be executed */
	    if (isset($symon['rrdtool_cmdline'])) {
		if (!is_executable($symon['rrdtool_cmdline'])) {
		    config_error('rrdtool_cmdline', 'cannot execute');
		    return 0;
		} else {
		    $this->cmdline = $symon['rrdtool_cmdline'];
		    return 1;
		}
	    } else {
		config_error('rrdtool_usage', 'is set to cmdline, but rrdtool_cmdline is not set');
		return 0;
	    }
	    break;
	case 'fifo':
	    /* determine if the fifo is readable */
	    if (isset($symon['rrdtool_fifo'])) {
		if (filetype($symon['rrdtool_fifo']) != 'fifo') {
		    config_error('rrdtool_fifo', "'".$symon['rrdtool_fifo']."' not a fifo");
		    return 0;
		}
		if (! is_writable($symon['rrdtool_fifo'])) {
		    config_error('rrdtool_fifo', "cannot write to '".$symon['rrdtool_fifo']."'");
		    return 0;
		}
	    } else {
		config_error('rrdtool_usage', 'is set to fifo, but rrdtool_fifo is not set');
	    }
	    break;
	default:
	    config_error('rrdtool_usage', "is not set to 'extension'|'cmdline'|'fifo'");
	    return 0;
	}

	$this->method = $symon['rrdtool_usage'];
    }

    function graph($filename, $args) {
	/* remove cruft */
	if (!is_array($args)) {
	    $temp = preg_split("/\n/", $args);
	} else {
	    $temp = $args;
	}
	$args = array();
	reset($temp);
	foreach ($temp as $t) {
	    if ($t == '') continue;
	    if (preg_match("/^\s+$/s", $t)) continue;
	    array_push($args, $t);
	}

	
	/* run via php module or cmdline */
	if ($this->extension) {
	    $ret = rrd_graph($filename, $args, count($args));
	    if (!is_array($ret)) {
		$ret = rrd_error();
		print_r($args);
		runtime_error("rrdtool reports: '".$ret."'");
		return 0;
	    }
	} else {
	    $cmdline = $this->cmdline . ' graph '. $filename;
	    reset($args);

	    foreach($args as $key => $value) {
		$cmdline .= " '".escapeshellarg($value)."'";
	    }
	    $cmdline .= ' 2>&1';
	    
	    unset($reta);
	    exec($cmdline, $reta, $ret);
	    if ($ret != 0) {
		unset($ret);
		foreach($reta as $key => $value) {
		    $ret .= '<pre>'.$value.'</pre><br>';
		}
		runtime_error("rrdtool reports: '".$ret."'");
		return 0;
	    }
	}
	return 1;
    }
}
?>
