<?php
/* $Id: setup.inc,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 * 
 * Configuration directives
 */

/* DEFAULT USER CONFIGURATION STARTS HERE */

/* 
 * rrdtool_usage   : how should rrdtool be called
 * - 'extension' = via a php loadable module, recompile your libphp to
 *                 include rrdtool support, or provide rrdtool.so in the php
 *                 module directory)
 * - 'cmdline'   = use rrdtool via the commandline, use rrdtool_cmdline to
 *                 specify where it can be found.  
 * - 'fifo'      = use rrdtool via syrrd, use rrdtool_fifo to specify where 
 *                 it can be found.
 *
 * rrdtool_cmdline : where can rrdtool be found. 
 */
//$symon['rrdtool_usage']='extension';

//$symon['rrdtool_usage']='cmdline';
//$symon['rrdtool_cmdline']='/usr/local/bin/rrdtool';

$symon['rrdtool_usage']='fifo';
$symon['rrdtool_fifo']='/symon/syrrd-fifo';

/* 
 * cache_dir       : where are generated graphs to be stored.
 *                   the files in this directory are removed when they are
 *                   stale, this is not a directory that can be shared with
 *                   other files. 
 * 
 * cache_duration  : how long until files are refreshed in seconds 
 */
$symon['cache_dir']='/symon/cache';
//$symon['cache_dir']='/var/www/symon/cache';
$symon['cache_duration']=5000;

/* 
 * host_tree       : where is the host tree located
 *                   symon expects this directory structure: 
 *                   <tree>/<host>/<rrds>
 */
$symon['host_tree']='/symon/rrds';

/* 
 * layout_dir      : location of layout files
 */
$symon['layout_dir']='/symon/layout/';

/*
 * group_add       : allow addition of groups
 * group_remove    : allow removal of groups
 * graph_edit      : allow adjusting graphs
 * graph_add       : allow addition of graphs
 * graph_remove    : allow removal of graphs
 */
$symon['group_add']=TRUE;
$symon['group_remove']=TRUE;
$symon['graph_edit']=TRUE;
$symon['graph_add']=TRUE;
$symon['graph_remove']=TRUE;

/* DEFAULT USER CONFIGURATION ENDS HERE */

/* make php verbose */
ini_set('display_errors', 1);
ini_set('log_errors', 0);
ini_set('error_reporting' , E_ALL);

/* constraints for rrdtool command line arguments */
$symon['constraints'] = array(
    '--width'  => array('max' => 2048, 'min' => 32, 'default' => 300),
    '-w'       => array('max' => 2048, 'min' => 32, 'default' => 300),
    '--heigth' => array('max' => 2048, 'min' => 32, 'default' => 225),
    '-h'       => array('max' => 2048, 'min' => 32, 'default' => 225),
    '--start'  => array('max' => 4294967296,    'min' => -4294967296,  'default' => -86400),
    '-s'       => array('max' => 4294967296,    'min' => -4294967296,  'default' => -86400),
    '--end'    => array('max' => 4294967296,    'min' => -4294967296,  'default' => -1),
    '-e'       => array('max' => 4294967296,    'min' => -4294967296,  'default' => -1),
    );

/* setup defaults for form variables */
$symon['defaults'] = array(
    'size' => array(
	'type'        => 'named',
	'default'     => 'normal',
	'namedvalues' => array(
	    'tiny'      => array( 'width' =>  100, 'heigth' =>  75 ),
	    'small'     => array( 'width' =>  200, 'heigth' => 125 ),
	    'normal'    => array( 'width' =>  300, 'heigth' => 225 ),
	    'big'       => array( 'width' =>  600, 'heigth' => 450 ),
	    'huge'      => array( 'width' => 1024, 'heigth' => 640 ),
	    'custom'    => ''
	    )
	),
    'timespan' => array(
	'type'        => 'named',
	'default'     => 'today',
	'namedvalues' => array(
	    'hour'       => array( 'start' => -3600 ),
	    'today'      => array( 'start' => -86400 ),
	    'week'       => array( 'start' => -604800 ),
	    'month'      => array( 'start' => -2419200 ),
	    'six_months' => array( 'start' => -14515200 ),
	    'custom'     => ''
	    )
	),
    'layout' => array(
	'type'        => 'named',
	'default'     => 'default',
	'namedvalues' => array(
	    'default'    => ''
	    )
	),
    'start' => array(
	'type'        => 'integer',
	'default'     => $symon['constraints']['--start']['default'],
	'bounds'      => $symon['constraints']['--start'],
	),
    'end' => array(
	'type'        => 'integer',
	'default'     => $symon['constraints']['--end']['default'],
	'bounds'      => $symon['constraints']['--end'],
	),
    'width' => array(
	'type'        => 'integer',
	'default'     => $symon['constraints']['--width']['default'],
	'bounds'      => $symon['constraints']['--width'],
	),
    'heigth' => array(
	'type'        => 'integer',
	'default'     => $symon['constraints']['--heigth']['default'],
	'bounds'      => $symon['constraints']['--heigth'],
	),
    );
/* maximum buffer for file loads */
$symon['loadbuffer'] = 8192;

?>
