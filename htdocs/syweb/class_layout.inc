<?php
/* $Id: class_layout.inc,v 1.7 2003/07/26 14:41:40 dijkstra Exp $ */

/* 
 * Layout class
 *
 * - load a layout from disk if a layout was specified
 * - provide a default layout with basic graphs on the host tree if no layout
 *   was specified
 */
require_once('class_vars.inc');
require_once('class_graph.inc');
require_once('class_text.inc');
require_once('class_lexer.inc');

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

	    $this->_load($name);	    
	} else {
	    $this->_generate_default();
	}

	if (!isset($this->name)) {
	    runtime_error('layout: no valid layout selected');
	    return 0;
	}
    }

    function _generate_default() {
	global $symon;
	
	if (!is_dir($symon["host_tree"])) {
	    config_error("host_tree", "does not point to a directory");
	    return 0;
	}

	$this->_set_name('default');
	/* get machines */
	$root_dir = dir($symon["host_tree"]);
	while ($machine = $root_dir->read()) {
	    if ($machine != '.' && 
		$machine != '..' && 
		is_dir($symon["host_tree"]."/".$machine)) {
		$groupvars = new Vars();
		$groupvars->set('host', $machine);
		$groupvars->set('dir', $symon["host_tree"].'/'.$machine);
		$groupvars->set('group', $machine);
		$this->_add_group($groupvars);
		/* get all graphs */
		$graph_dir = dir($symon["host_tree"].'/'.$machine);
		while ($item = $graph_dir->read()) {
		    if ($item != '.' &&
			$item != '..' &&
			preg_match("/^([a-z]+)(_([a-z]+))?([0-9]?).rrd$/", $item)) {
			$v = new Vars();
			$v->set('graphdefault', 'true');
			$v->set('rrdfile', $symon["host_tree"].'/'.$machine.'/'.$item);
			$g = new Graph($groupvars, $v);
			$this->_add_item($machine, $g);
		    }
		}
	    }
	}
    }	

    function _set_name($name) {
	global $symon;

	if ($name == '') {
	    runtime_error('layout: need a valid name');
	    return 0;
	}

	$this->_reset();
	$this->name = $name;
    }

    function _add_group(&$vars) {
	if (get_class($vars) != 'vars') {
	    print_r($vars);
	    runtime_error('layout: internal: add_group(vars) - vars are not variables');
	}

	if (!$vars->defp('group')) {
	    $this->_display();
	    runtime_error('layout: need a valid group name for a group to add');
	}

	$name = $vars->get('group');
	if (isset($this->groupvars[$name])) {
	    $this->_display();
	    runtime_error("layout: group $name has already been defined");
	}
	$this->groupvars[$name] = $vars;
	$this->groups[$name] = array();
    }

    function _add_item($groupname, &$value) {
	if (!isset($this->groupvars[$groupname])) {
	    $this->_display();
	    runtime_error("layout: cannot add item $value : group $groupname has not been defined");
	}
	array_push($this->groups[$groupname], $value);
    }

    function _reset() {
	/* reset current layout */
	unset($this->groups);
	unset($this->groupvars);
	unset($this->name);
    }

    function _load($name) {
	global $symon;

	if ($name == '' || $name == 'default' || $name == 'empty') {
	    runtime_error('layout: need a valid layout name to load');
	    return 0;
	}

	$name = normalise_filename($name);
	$file = $symon["layout_dir"].'/'.$name.'.layout';

	$lexer = new Lexer();
	$lexer->load($name);
	$groupvars = 0;

	$token = $lexer->next_token();
	do {
	    if ($token === 0) {
		$token_string = '';
	    } else {
		$token_string = $token;
	    }

	    switch ($token_string) {
	    case 'name':
		$name = $lexer->next_token();
		$this->_set_name($name);
		$this->_parse_semicolon($lexer);
		break;
	    case 'group':
		$groupname = $lexer->next_token();
		$eol = $lexer->next_token();
		if ($eol == ',') {
		    $groupvars = $this->_parse_vars($lexer);
		} else {
		    $lexer->unget($eol);
		    $groupvars = new Vars();
		}
		$groupvars->set('group', $groupname);
		$this->_add_group($groupvars);
		$this->_parse_semicolon($lexer);
		break;
	    case 'graph':
		$vars = $this->_parse_vars($lexer);
		$item = new Graph($groupvars, $vars);
		$this->_add_item($groupname, $item);
		$this->_parse_semicolon($lexer);
		break;
	    case 'text':
		$text = $lexer->next_token();
		$item = new Text($text);
		$this->_add_item($groupname, $item);
		$this->_parse_semicolon($lexer);		
		break;
	    default:
		$lexer->parse_error('Expected name|group|graph');
		break;
	    }

	    $token = $lexer->next_token();
	} while (!$lexer->is_eof());

	if (isset($symon['layout_debug'])) {
	    $this->_display();
	}
    }
    
    function _parse_vars(&$lexer) {
	$vars = new Vars();

	$token = '';

	while ($token != ';') {
	    $name = $lexer->next_token();

	    $equals = $lexer->next_token();
	    if ($equals != '=') {
		$this->_display();
		$lexer->parse_error('Expecting name=value');
	    }

	    $value = $lexer->next_token();
	    $vars->set($name, $value);

	    $token = $lexer->next_token();
	    if ($token != ',' && $token != ';') {
		$lexer->parse_error('Expecting , or ;');
	    }
	}

	$lexer->unget_chr($token);

	return $vars;
    }

    function _parse_semicolon(&$lexer) {
	$token = $lexer->next_token();
	if ($token != ';') {
	    $lexer->parse_error('Expected ;');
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
		foreach($items as $item) {
		    $item->render();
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
		    print "\xa   ".$key.'='.$value->_display();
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
