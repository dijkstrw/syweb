<?
/* $Id: graph.php,v 1.3 2003/06/19 06:20:59 dijkstra Exp $
 *
 * Construct a graph from a posted set of parameters
 *
 * The rrdtool php module does not relinquish memory. To minimize system impact
 * at most one graph should be created with in one go. 
 */
require_once("setup.inc");
require_once("class_cache.inc");
require_once("class_rrdtool.inc");
require_once("tools.inc");

function output_picture($filename) {
//    header("content-type: image/png");
    header("content-type: image/gif");
//    header("content-type: text/plain");
//    print("\xa");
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

	if (is_readable($graph_file)) {
	    output_picture($graph_file);
	} else {
	    runtime_error("cannot read graph file");
	}
    }
}
?>
