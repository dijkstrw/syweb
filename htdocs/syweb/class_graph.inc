<?php
/* $Id: class_graph.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 * 
 * Graph class
 * - manage inputs from user, standard graph definitions and constraints
 * 
 * 
 */
require_once('class_session.inc');
require_once('setup.inc');
require_once('class_vars.inc');
class Graph {
    var $template;
    var $vars;
    var $layout_vars;
    var $graph_vars;
    var $session;
    var $definition;

    function Graph(&$session, &$layout_vars, &$graph_vars) {
	
	$this->definition = '';

	/* create local state by combining group and local graph args */
	$temp_vars = new Vars();
	$this->vars = new Vars();
	$this->layout_vars = $layout_vars;
	$this->graph_vars = $graph_vars;
	$this->session = $session;
	$temp_vars->merge($layout_vars, $graph_vars);
	$this->vars->merge($temp_vars, $this->session->getvars());

	/* load graph defaults if 'file' and 'graphdefault' are set */
	if ($this->vars->defp('rrdfile') && $this->vars->defp('graphdefault')) {
	    $f = $this->vars->get('rrdfile');
	    if (is_file($f) && 
		preg_match("/^(.*\/)?(cpu|if|io|mem|pf|proc|debug)(_([a-z]+))?([0-9]?).rrd$/", 
			   $f, $match)) {
		$rrdtype = $match[2];
		$rrdwhat = $match[4];
		$rrdwhich = $match[5];
		$this->vars->set('title', $rrdtype.'('.$rrdwhat.$rrdwhich.') of '.$this->vars->get('group'));
		
		$template = '';
		include($rrdtype.'_defaults.inc');
		if ($template == '') {
		    runtime_error('could not load default settings for type '.$rrdtype.'("'.$f.'")');
		    return 0;
		}
		$this->template = preg_split("/\n/", $template);
	    }
	}

	/* set cachename to end in .png */
	if ($this->vars->defp('cachename')) {
	    if (preg_match("/^([^.]+)(\..*)?$/", $this->vars->get('cachename'), $match)) {
		$this->vars->set('cache_img', $match[1].'.png');
		$this->vars->set('cache_code', $match[1].'.txt');
	    }
	}

	/* load template if supplied by user */
	if ($this->vars->defp('template')) {
	    $this->template = preg_split("/\n/", $this->vars->get('template'));
	}

	/* load recipe if supplied by user */
	if ($this->vars->defp('recipe')) {
	    $this->load($this->vars->get('recipe'));
	}
    }

    function url() {
	/* $this->save needs to be called first! */
	print '<img src="graph.php?'.$this->session->cache->getlink($this->vars->get('cache_img')).'">';	
    }
    
    function save() {
	/* cache_code is where the graph recipe is to be stored */
	if (!$this->vars->defp('cache_code')) {
	    runtime_error("have no cache_code for graph!");
	}
	/* prepare the definition */
	$this->preprocess();
	$this->constrain();
	/* write out */
	$this->session->cache->insert($this->vars->get('cache_img'), $this->vars->tostring());
	$this->session->cache->insert($this->vars->get('cache_code'), $this->vars->tostring());
	save($this->session->cache->getfile($this->vars->get('cache_code')), $this->definition);
    }

    function load($filename) {
	/* load recipe */
	$this->definition = load($filename);
    }

    function render() {
	global $symon;
	$cache = $this->session->getcache();
	require_once("class_rrdtool.inc");
	$rt = new RRDTool();
	if (!$this->vars->defp('cachename')) {
	    runtime_error("have no cachename for graph!");
	}
	if (!$cache->iscached($this->vars->get('cachename'))) {
	    $cache->add($this->vars->get('cachename'));
	    $t = $cache->getfile($this->vars->get('cachename'));
	    if (!isset($this->definition)) {
		$this->preprocess();
		$this->constrain();
	    }
	    $rt->graph($t, $this->definition);
	}
    }
//	if ($symon["graph_edit"] == TRUE) {
//	    print '
    //           <a href="edit.php?"><img src="'.$cache->getlink($this->vars->get('cachename')).'"></a>';
//	} else {
//	    print '
    //       <img src="'.$cache->getlink($this->vars->get('cachename')).'"> ';
//	}
//    }
    /* fill template with variables */
    function preprocess() {
	$definition = '';
	if (!isset($this->template) || !is_array($this->template)) {
	    return;
	}
	reset($this->template);
	foreach ($this->template as $t) {
	    if (preg_match("/^(.+)\%([^%]+)\%(.*)$/", $t)) {
		/* search for %varname% */
		while (preg_match("/^(.+)\%([^%]*)\%(.*)$/", $t, $match)) {
		    $definition .= $match[1];
		    if ($this->vars->defp($match[2])) {
			/* found, insert variable */
			$definition .= $this->vars->get($match[2]);
		    } else {
			/* found %nonvar% */
			$definition .= '%'.$match[2].'%';
		    }
		    $t = $match[3];
		}
		/* done matching, add remainder of line */
		$definition .= $t;
	    } else {
		/* no match, add line */
		$definition .= $t;
	    }
	    /* add linebreak after line */
	    $definition .= "\n";
	}
	$this->definition = preg_split("/\n/", $definition);
    }
    /* constrain arguments */
    function constrain() {
	global $symon;

	$definition = '';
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
}
    
?>
