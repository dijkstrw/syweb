<?
/* $Id: graph.php,v 1.4 2003/07/12 12:01:55 dijkstra Exp $*/

$runtime_args['cache_keepstale']=1;
$runtime_args['rrdtool_debug']=1;

require_once("setup.inc");
require_once("class_cache.inc");
require_once("class_rrdtool.inc");
require_once("tools.inc");

function output_picture($filename) {
    global $symon;

    $wait = $symon['graph_max_wait'];
    
    while (!is_readable($filename) && $wait > 0) {
	sleep(1);
	$wait -=1;
    }
    
    if (!is_readable($filename)) {
	runtime_error("cannot read graph file");
    }

    header("content-type: image/gif");
    readfile($filename);
}

/* get request */
if ($_REQUEST) {
    list($k) = array_keys($_REQUEST);
    if (preg_match("/^([0-9a-f]+)/", $k, $match)) {
	$key = $match[1];
	$filename = $cache->getfilename($key);
	$extension = get_extension($filename);
	if ($extension == 'txt') {
	    $definition = load($filename);
	    $cache->expire_key($key);
	    $rrdtool = new RRDTool();
	    $graph_file = $cache->obtain_filecache($key);
	    $rrdtool->graph($graph_file, $definition);
	} else {
	    $graph_file = $filename;
	}
	output_picture($graph_file);
    }
}
?>
