<?php
/* $Id: class_layout.inc,v 1.2 2003/03/07 15:49:05 dijkstra Exp $
 * 
 * Layout class
 * - load a layout from disk if a layout was specified
 * - provide a default layout if no layout is specified
 *
 * layout consists of
 * - groups with a name that consist of
 *   - a number of items (graph or html)
 */
require_once("class_vars.inc");
require_once("class_session.inc");

require_once("setup.inc");
require_once("error.inc");
require_once("tools.inc");

class Layout {
    var $id;           /* name for this layout */
    var $ext = 'sly';  /* extension for layout files */
    var $groups;       /* layout itself */
    var $groupvars;    /* vars pertaining to the layout */

    function Layout($name = '') {
	global $symon;
	
	$this->id = "";

	/* check inputs */
	if (!isset($symon["layout_dir"])) {
	    config_error("layout_dir", "is not set");
	    return 0;
	}
	if (!is_dir($symon["layout_dir"])) {
	    config_error("layout_dir", "does not point to a directory");
	    return 0;
	}
	if (!is_dir($symon["host_tree"])) {
	    config_error("host_tree", "does not point to a directory");
	    return 0;
	}
	
	/* check if a default layout is called for */
	if ($name == '') {
	    $this->id = 'default';
	    /* get machines */
	    $root_dir = dir($symon["host_tree"]);
	    while ($machine = $root_dir->read()) {
		if ($machine != '.' && 
		    $machine != '..' && 
		    is_dir($symon["host_tree"]."/".$machine)) {
		    $v = new Vars();
		    $v->set('host', $machine);
		    $v->set('dir', $symon["host_tree"].'/'.$machine);
		    $this->groupvars[$machine] = $v;
		    /* get all graphs */
		    $graph_dir = dir($symon["host_tree"].'/'.$machine);
		    while ($item = $graph_dir->read()) {
			if ($item != '.' &&
			    $item != '..' &&
			    preg_match("/^([a-z]+)(_([a-z]+))?([0-9]?).rrd$/", $item)) {
			    if (!isset($this->groups[$machine]) || 
				!is_array($this->groups[$machine])) {
				$this->groups[$machine] = array();
			    }
			    $v = new Vars();
			    $v->set('graphdefault', 'true');
			    $v->set('rrdfile', $symon["host_tree"].'/'.$machine.'/'.$item);
			    array_push($this->groups[$machine], 'graph '.$v->tostring());
			}
		    }
		}
	    }
	} else {
	    $this->load($name);
	}
	
	/* check that a layout was loaded */
	if ($this->id == '') {
	    runtime_error('layout: no valid layout selected');
	    return 0;
	}
    }

    function save($name) {
	global $symon;

	if ($name == '') {
	    runtime_error('layout: need a valid layout name to save');
	    return 0;
	}

	/* output current layout */
	$data = 'id '.$this->id."\n";

	/* output groups and their members */
	reset($this->groups);
	
	if (is_array($this->groups)) {
	    foreach ($this->groups as $group => $items) {
		$data .= 'group '.$group."\n";
		if (isset($this->groupvars[$group])) {
		    $data .= 'vars '.$this->groupvars[$group]->tostring()."\n";
		}
		
		reset($items);
		foreach ($items as $key => $value) {
		    if (preg_match("/^([^ ]+) (.*)$/", $value, $match)) {
			$key = $match[1];
			$value = $match[2];
			if ($value == 'id' || $value == 'group' || preg_match("/ /", $key)) {
			    runtime_error('layout: illegal key "'.$key.'" in item list');
			    break;
			}
			$data .= $key.' '.$value."\n";
		    } else {
			runtime_error('layout: could not find key/value pair in "'.$value.'"');
		    }
		}
	    }
	}

	$name = normalise_filename($name);
	$file = $symon["layout_dir"].'/'.$name.'.'.$this->ext;

	save($file, $data);
    }

    function load($name) {
	global $symon;

	if ($name == '') {
	    runtime_error('layout: need a valid layout name to load');
	    return 0;
	}

	$name = normalise_filename($name);
	$file = $symon["layout_dir"].'/'.$name.'.'.$this->ext;

	/* reset current layout */
	unset($this->groups);
	unset($this->id);

	/* expect: id */
	$buffer = load($file);
	$lines = preg_split("/\n/", $buffer);

	if (!preg_match("/^id (.*)$/", $lines[0], $match)) {
	    print $lines[0];
	    runtime_error('layout: layout file "'.$file.'" does not start with an id');
	    return 0;
	}
	$this->id = $match[1];
	array_shift($lines);

	$new_group = '';

	foreach ($lines as $line) {
	    /* check group */
	    if (preg_match("/^group (.*)$/", $line, $match)) {
		$new_group = $match[1];
		if (isset($this->groups[$new_group])) {
		    runtime_error('layout: '.$file.': group '.$new_group.' encountered more than once');
		    return 0;
		}
		$this->groups[$new_group] = array();
		continue;
	    }
	    /* item */
	    if (preg_match("/^([^ ]+) (.*)$/", $line, $match)) {
		if (!isset($this->groups[$new_group]) || 
		    !is_array($this->groups[$new_group])) {
		    runtime_error('layout: '.$file.': item before group statement');
		    return 0;
		}
		if ($match[1] == 'vars') {
		    $this->groupvars[$new_group] = new Vars($match[2]);
		} else {
		    array_push($this->groups[$new_group], $match[1].' '.$match[2]);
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
	global $session;

	reset($this->groups);
	if (is_array($this->groups)) {
	    foreach($this->groups as $group => $items) {
		print '
        <!-- item start -->
        <div class="header">
	 <a class="header" name="'. $group . '">'. $group. '</a><br />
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
			require_once('class_graph.inc');
			$v = new Vars($arguments);
			$v->set('group', $group);
			$v->set('cachename', $group.'_'.$key);
			$g = new Graph($this->groupvars[$group], $v);
			$g->save();
			$g->url();
		    }
		}
      print '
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
	print "\xa id=".$this->id;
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
}
?>
