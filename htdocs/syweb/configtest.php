<?php
/* 
 * $Id: configtest.php,v 1.3 2003/06/09 18:20:14 dijkstra Exp $
 *
 * Test the current configuration for problems
 */

require_once("setup.inc");

ini_set("display_errors", 1);
ini_set("log_errors", 0);
ini_set("error_reporting" , E_ALL);

/* Test PHP configuration */
print "<pre>Printing apache configuration: ";
print "\xa"." server = ";
if (isset($HTTP_SERVER_VARS["SERVER_SIGNATURE"])) {
	if (preg_match("/.*Apache\/([0-9.]+)/i", $HTTP_SERVER_VARS["SERVER_SIGNATURE"], $match)) {
		print "apache v".$match[1];
	} else {
		print "unknown (".$HTTP_SERVER_VARS["SERVER_SIGNATURE"].")";
	}
} else {
	print "unknown";
}
print "\xa"." document_root = ";
if (isset($HTTP_SERVER_VARS["DOCUMENT_ROOT"])) {
	print $HTTP_SERVER_VARS["DOCUMENT_ROOT"].' ';
	if ($HTTP_SERVER_VARS["DOCUMENT_ROOT"] == '/htdocs') {
		print "(chrooted?)";
	} 
}
print "\xa"."done</pre>";

print "<pre>Testing session: ";
require_once("class_session.inc");
$session->_test();
print "\xa"."done</pre>";

print "<pre>Testing rrdtool: ";
require_once("class_rrdtool.inc");
$r = new RRDTool();
$r->_test();
print "\xa"."done</pre>";

print "<pre>Testing cache: ";
require_once("class_cache.inc");
$cache->_display();
print "\xa"."done</pre>";

print "<pre>Testing layout: ";
require_once("class_layout.inc");
$l = new Layout();
print "\xa writing.";
$l->save('default');
print "\xa reading.";
$l->load('default');
$l->_display();
$l->render();
print "\xa"."done</pre><br>";
