<?php
/* $Id: class_graph.inc,v 1.6 2003/07/25 12:31:04 dijkstra Exp $ */

/*
 * Graph class
 * 
 * Generates rrdtool recipes by rewriting a template using a joined set of all
 * variables (layout vars, graph vars, session vars - in order of precendence).
 */
require_once('class_session.inc');
require_once('class_cache.inc');
require_once('setup.inc');
require_once('class_vars.inc');
require_once('graph_defaults.inc');

class Graph {
    var $template;
    var $vars;
    var $layout_vars;
    var $graph_vars;
    var $definition;
    var $url;

    function Graph(&$layout_vars, &$graph_vars) {
	global $session;

	$this->definition = '';
	unset($this->url);

	/* create local state by combining group and local graph args */
	$temp_vars = new Vars();
	$this->vars = new Vars();
	$this->layout_vars = $layout_vars;
	$this->graph_vars = $graph_vars;
	$temp_vars->merge($layout_vars, $graph_vars);
	$this->vars->merge($temp_vars, $session->getvars());

	/* load graph defaults if 'file' and 'graphdefault' are set */
	if ($this->vars->defp('rrdfile')) { 
	    $f = $this->vars->get('rrdfile');
	    if (is_file($f) && 
		preg_match("/^(.*\/)?(cpu|if|io|mem|pf|proc|debug|mbuf)(_([a-z]+))?([0-9]?).rrd$/", 
			   $f, $match)) {
		$rrdtype = $match[2];
		$rrdwhat = $match[4];
		$rrdwhich = $match[5];
		$this->vars->set('rrdtype', $rrdtype);
		$this->vars->set('rrdwhat', $rrdwhat);
		$this->vars->set('rrdwhich', $rrdwhich);
		$this->vars->set('title', $rrdtype.'('.$rrdwhat.$rrdwhich.') of '.$this->vars->get('group'));

		if ($this->vars->defp('graphdefault')) {
		    $template = get_default_template($rrdtype);
		    $this->template = preg_split("/\n/", $template);
		}
	    }
	}

	/* load template if supplied by user */
	if ($this->vars->defp('template')) {
	    $this->template = preg_split("/\n/", $this->vars->get('template'));
	}
    }
    
    function render() {
	$this->_save();
			print '
<div class="graph">
<img src="graph.php?'. $this->_url() . '">
</div>
';
    }

    function _url() {
	if (!isset($this->url)) {
	    runtime_error("need to save the graph before an url can be requested");
	    return '';
	} else {
	    return $this->url;
	}
    }

    
    function _save() {
	global $cache;
	
	$this->preprocess();
	$this->constrain();
	
	$seed = $this->vars->tostring();
	$graph_command = implode("\n", $this->definition); 
	$this->url = $cache->insert($graph_command, '.txt', $seed);
    }

    function anchor() {
    }
       
    /* fill template with variables */
    function preprocess() {
	$definition = '';
	if (!isset($this->template) || !is_array($this->template)) {
	    return;
	}
	reset($this->template);

	foreach ($this->template as $t) {
	    if (preg_match("/%([^%0-9][^%]*)%/", $t)) {
		$items = preg_split("/%([^%0-9][^%]*)%/", $t, -1, PREG_SPLIT_DELIM_CAPTURE);
		$definition .= array_shift($items);
		while ($key = array_shift($items)) {
		    if ($this->vars->defp($key)) {
			$definition .= $this->vars->get($key);
		    } else {
			$definition .= '%'.$key.'%';
		    }
		    $definition .= array_shift($items);
		}
	    } else {
		$definition .= $t;
	    }

	    $definition .= "\n";
	}

	$this->definition = preg_split("/\n/", $definition);
    }
    /* constrain arguments */
    function constrain() {
	global $symon;

	$definition = '';
	if (!is_array($this->definition)) {
	    return 1;
	}

	reset($this->definition);
	foreach ($this->definition as $t) {
	    if (preg_match("/^([^-]*)(-[^ ]+) ([^ ]+)(.*)$/", $t)) {
		while (preg_match("/^([^-]*)(-[^ ]+) ([^ ]+)(.*)$/", $t, $match)) {
		    $definition .= $match[1];
		    foreach ($symon['constraints'] as $k => $v) {
			if ($k == $match[2]) {
			    if (is_array($symon['constraints'][$k])
				&& isset($symon['constraints'][$k]["max"])
				&& ($match[3] > $symon['constraints'][$k]["max"])) {
				$match[3] = $symon['constraints'][$k]["max"];
			    }
			    if (is_array($symon['constraints'][$k])
				&& isset($symon['constraints'][$k]["min"])
				&& ($match[3] < $symon['constraints'][$k]["min"])) {
				$match[3] = $symon['constraints'][$k]["min"];
			    }
			}
		    }
		    $definition .= $match[2].' '.$match[3];
		    $t = $match[4];
		}
	    }
	    $definition .= $t."\n";
	}
	$this->definition = preg_split("/\n/", $definition);
    }
    
    function _display() {
	print "\xa template = ";
	foreach ($this->template as $line) {
	    print $line . "|";
	}
	print "\xa vars = ". $this->vars->tostring();
	print "\xa layout_vars = ". $this->layout_vars->tostring();
	print "\xa graph_vars = ". $this->graph_vars->tostring();
	print "\xa definition = ". $this->definition;
	if (isset($this->url)) {
	    print "\xa url = ". $this->url;
	}
    }

}
    
?>
