<?php
/* $Id: class_session.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 * 
 * Session class
 * - provides support for user interaction
 * - unifies all access to information for the user: the cache used for this
 *   session is allocated here.
 * - parses information obtained from forms, holds defaults for this
 *   information if none was supplied by the user
 * 
 * Currently this class does not persist user supplied information across
 * multiple requests.
 */
require_once("class_cache.inc");
require_once("class_vars.inc");
require_once("tools.inc");

class Session {
    var $cache;
    var $vars;

    function Session() {
	$this->cache = new Cache();
	$this->vars = new Vars();
    }

    function getcache() {
	return $this->cache;
    }

    function getvars() {
	return $this->vars;
    }

    function getform($name) {
	global $symon;

	if (isset($_REQUEST[$name])) {
	    $value = $_REQUEST[$name];
	}

	if (!isset($value)) {
	    $value = getformdefault($name);
	} else {
	    $value = getformconstrained($name, $value);
	}
	
	/* unroll items if named var selected */
	if ($symon['defaults'][$name]['type'] == 'named') {
	    $s = $symon['defaults'][$name]['namedvalues'][$value];
	    if (is_array($s)) {
		foreach ($s as $k => $v) {
		    $this->vars->set($k, $v);
		}
	    }
	}
	$this->vars->set($name, $value);

	return $value;
    }

    function get($n) {
	if ($this->vars->defp($n)) {
	    return $this->vars->get($n);
	}
    }

    function printoptions($name, $options) {
	foreach($options as $k => $v) {
	    print '<option ';
	    if ($this->vars->defp($name) &&
		$this->vars->get($name) == $k) {
		print 'selected ';
	    }
	    print 'value="'.$k.'">'.$v."</option>\xa";
	}
    }

    function purge() {
	$vars = new Vars();
    }
    
    function _display() {
	$this->vars->_display();
    }
}
?>