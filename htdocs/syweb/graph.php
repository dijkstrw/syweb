<?
/* $Id: graph.php,v 1.1 2003/03/07 10:56:44 dijkstra Exp $
 *
 * Construct a graph from a posted set of parameters
 *
 * The rrdtool php module does not relinquish memory. To minimize system impact
 * at most one graph should be created with in one go. 
 */
require_once("setup.inc");
require_once("class_vars.inc");
require_once("class_graph.inc");
require_once("class_session.inc");
require_once("tools.inc");

function output_picture($filename) {
//    header("content-type: image/png");
    header("content-type: text/plain");
//    print("\xa");
    readfile($filename);
}

/* get request */
if ($_REQUEST) {
    list($k) = array_keys($_REQUEST);
    if (preg_match("/^([0-9a-z]+)(.*)$/", $k, $match)) {
	$s = new Session();
	/* check if the image is available */
	$c = $s->getcache();
	$c->add($match[1].'.txt');
	$picture = $match[1].'.png';
	$recipe  = $c->getfile($match[1].'.txt');
	if (is_readable($picture)) {
	    output_picture($picture);
	}
        /* load recipe */
	$v = new Vars(); $t = new Vars();
	$v->set('recipe', $recipe);
	$v->set('cachename', $picture);
	$g = new Graph($s, $v, $t);
//	$g->render();
	$picture = $c->getfile($picture);
	output_picture($picture);
    }
}
?>
