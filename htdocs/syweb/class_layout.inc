<?php
/* $Id: class_layout.inc,v 1.5 2003/07/13 14:52:28 dijkstra Exp $ */

/* 
 * Layout class
 *
 * - load a layout from disk if a layout was specified
 * - provide a default layout with basic graphs on the host tree if no layout
 *   was specified
 */
require_once('class_vars.inc');
require_once('class_graph.inc');

require_once('setup.inc');
require_once('error.inc');
require_once('tools.inc');

class Layout {
    var $name;
    var $groups;
    var $groupvars;

    function Layout($name = '') {
	global $symon;
	
	if ($name != '') {
	    if (!isset($symon["layout_dir"])) {
		config_error("layout_dir", "is not set");
		return 0;
	    }
	    if (!is_dir($symon["layout_dir"])) {
		config_error("layout_dir", "does not point to a directory");
		return 0;
	    }

	    $this->load($name);	    
	} else {
	    $this->generate_default();
	}

	if (!isset($this->name)) {
	    runtime_error('layout: no valid layout selected');
	    return 0;
	}
    }

    function generate_default() {
	global $symon;
	
	if (!is_dir($symon["host_tree"])) {
	    config_error("host_tree", "does not point to a directory");
	    return 0;
	}

	$this->set_name('default');
	/* get machines */
	$root_dir = dir($symon["host_tree"]);
	while ($machine = $root_dir->read()) {
	    if ($machine != '.' && 
		$machine != '..' && 
		is_dir($symon["host_tree"]."/".$machine)) {
		$v = new Vars();
		$v->set('host', $machine);
		$v->set('dir', $symon["host_tree"].'/'.$machine);
		$this->add_group($machine, $v);
		/* get all graphs */
		$graph_dir = dir($symon["host_tree"].'/'.$machine);
		while ($item = $graph_dir->read()) {
		    if ($item != '.' &&
			$item != '..' &&
			preg_match("/^([a-z]+)(_([a-z]+))?([0-9]?).rrd$/", $item)) {
			$v = new Vars();
			$v->set('graphdefault', 'true');
			$v->set('rrdfile', $symon["host_tree"].'/'.$machine.'/'.$item);
			$this->add_item($machine, 'graph '.$v->tostring());
		    }
		}
	    }
	}
    }	

    function set_name($name) {
	global $symon;

	if ($name == '') {
	    runtime_error('layout: need a valid name');
	    return 0;
	}

	$this->reset();
	$this->name = $name;
    }

    function add_group($name, $vars='') {
	if (isset($this->groupvars[$name])) {
	    $this->_display();
	    runtime_error("layout: group $name has already been defined");
	}
	$this->groupvars[$name] = $vars;
	$this->groups[$name] = array();
    }

    function set_group_vars($name, &$vars) {
	if (!isset($this->groupvars[$name])) {
	    $this->_display();
	    runtime_error("layout: cannot add vars to group $name: group has not been defined");
	}
	$this->groupvars[$name] = $vars;
    }

    function add_item($groupname, $value) {
	if (!isset($this->groupvars[$groupname])) {
	    $this->_display();
	    runtime_error("layout: cannot add item $value : group $groupname has not been defined");
	}
	array_push($this->groups[$groupname], $value);
    }

    function reset() {
	/* reset current layout */
	unset($this->groups);
	unset($this->groupvars);
	unset($this->name);
    }

    function load($name) {
	global $symon;

	if ($name == '' || $name == 'default' || $name == 'empty') {
	    runtime_error('layout: need a valid layout name to load');
	    return 0;
	}

	$name = normalise_filename($name);
	$file = $symon["layout_dir"].'/'.$name.'.layout';

	/* expect: id */
	$buffer = load($file);
	$lines = preg_split("/\n/", $buffer);

	if (!preg_match("/^name (.*)$/", $lines[0], $match)) {
	    print $lines[0];
	    runtime_error('layout: layout file "'.$file.'" does not start with <name>');
	    return 0;
	}
	$this->set_name($match[1]);
	array_shift($lines);

	$new_group = '';

	foreach ($lines as $line) {
	    /* check group */
	    if (preg_match("/^group (.*)$/", $line, $match)) {
		$new_group = $match[1];
		$this->add_group($new_group);
		continue;
	    }
	    /* item */
	    if (preg_match("/^([^ ]+) (.*)$/", $line, $match)) {
		if ($match[1] == 'vars') {
		    $this->set_group_vars($new_group, $match[2]);
		} else {
		    $this->add_item($new_group, $match[1].' '.$match[2]);
		}
		continue;
	    }
	    /* whitespace */
	    if (preg_match("/^\s*$/", $line)) {
		continue;
	    }
	    /* unknown */
	    $this->_display();
	    runtime_error('layout: '.$file.': unknown statement: "'.$line.'"');
	    return 0;
	}
    }

    function render() {

	reset($this->groups);
	if (is_array($this->groups)) {
	    foreach($this->groups as $group => $items) {
		print '
<div class="group">
<div class="header">
<a class="header" name="'. $group . '">'. $group. '</a>
</div>
';
		reset($items);
		foreach($items as $key => $value) {
		    if (!preg_match("/^([^ ]+) (.*)$/", $value, $match)) {
			runtime_error('layout: "'.$value.'" unknown statement');
			return 0;
		    }

		    $class = $match[1];
		    $arguments = $match[2];
		    if ($class == 'graph') {
			$v = new Vars($arguments);
			$v->set('group', $group);
			$g = new Graph($this->groupvars[$group], $v);
			$g->save();
			print '
<div class="graph">
<img src="graph.php?'. $g->url() . '">
</div>
';
		    }
		}
      print '
</div>
<div class="item-footer"></div>
';
	    }
	}
    }

    function getgrouptitles() {
	$a = array();
	if (is_array($this->groups)) {
	    reset($this->groups);
	    foreach($this->groups as $group => $value) {
		array_push($a, $group);
	    }
	}
	return $a;
    }

    function _display() {
	print "\xa name=".$this->name;
	print "\xa layout=";
	if (is_array($this->groups)) {
	    reset($this->groups);
	    foreach($this->groups as $group => $items) {
		print "\xa  ".$group.'=';
		print "\xa   vars ".$this->groupvars[$group]->tostring();
		foreach ($items as $key => $value) {
		    print "\xa   ".$key.'='.$value;
		}
	    }
	}
    }

    function _test() {
	$this->_display();
	$this->render();
    }
}
?>
