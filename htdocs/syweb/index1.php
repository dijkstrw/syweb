<?php
/* $Id: index1.php,v 1.1 2005/02/16 20:22:30 dijkstra Exp $ */

require_once("class_session.inc");
require_once("class_layout.inc");

if (isset($symon['layout_dir'])) {
    $layout_dir = dir($symon['layout_dir']);
    $layouts = array();
    while ($layout = $layout_dir->read()) {
	$file_layout = $symon['layout_dir'].'/'.$layout;
	$extension = get_extension($layout);
	$layout = basename($layout, '.layout');
	if (is_file($file_layout) && $extension == 'layout') {
	    $symon['defaults']['layout']['namedvalues'][$layout] = $layout;
	}
    }
    $symon['defaults']['layout']['namedvalues']['default'] = 'default';
}

$session->getform('start');
$session->getform('end');
$session->getform('width');
$session->getform('heigth');
$session->getform('layout');
$session->getform('timespan');
$session->getform('size');

$hidden = '';
?>
<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Transitional//EN" "DTD/xhtml1-transitional.dtd">
<html>
<head>
 <meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
 <title>symon statistics</title>
 <link rel="stylesheet" href="symon1.css" type="text/css" />
</head>

<body bgcolor="#ffffff">
<table width="100%">
<tr>
 <td><img src="symon.png" width="149" alt="[symon]" /></td>
 <td width="100%">
  <form action="index1.php" method="post">
   <input type="hidden" name="action" value="view">
   <table align="right" class="controls">
    <tr>
<?php
	if (isset($symon['layout_dir'])) {
?>
     <td class="boldright">layout</td>
     <td>
      <select size=1 name="layout">
<?php	$session->printoptions('layout',
	    $symon['defaults']['layout']['namedvalues']); ?>
      </select>
     </td>
<?php   } // endif layout_dir ?>
    <td class="boldright">timespan</td>
    <td>
     <select size=1 name="timespan">
<?php	$values = array();

	foreach ($symon['defaults']['timespan']['namedvalues'] as
	    $key => $value) {
		$values[$key] = $key;
	}

	$session->printoptions('timespan', $values); ?>
     </select>
    </td>

    <td class="boldright">size</td>
    <td>
     <select size=1 name="size">
<?php	$values = array();

	foreach ($symon['defaults']['size']['namedvalues'] as $key => $value) {
		$values[$key] = $key;
	}

	$session->printoptions('size', $values); ?>
     </select>
    </td>

    <td><input type="submit" value="redraw"></td>
  </tr>
<?php
	if ($session->get('timespan') == 'custom') { ?>
  <tr>
    <td>&nbsp;</td>
    <td class="boldright">timespan:</td>
    <td class="boldright">start</td>
    <td><input type="text" size=10 name="start" value="<?php
    		echo $session->get("start") ?>"></td>
    <td class="boldright">end</td>
    <td><input type="text" size=10 name="end" value="<?php
		echo $session->get("end") ?>"></td>
  </tr>
<?php
	} else {
		$hidden = '<input type="hidden" name="start" value="' .
		    $session->get("start") . '">' . "\n" .
		    '<input type="hidden" name="end" value="' .
		    $session->get("end") . '">';
	}

	if ($session->get('size') == 'custom') { ?>
  <tr>
    <td>&nbsp;</td>
    <td class="boldright">size:</td>
    <td class="boldright">width</td>
    <td><input type="text" size=10 name="width" value="<?php
		echo $session->get("width") ?>"></td>
    <td class="boldright">heigth</td>
    <td><input type="text" size=10 name="heigth" value="<?php
		echo $session->get("heigth") ?>"></td>
  </tr>
<?php
	} else {
		$hidden .= '<input type="hidden" name="width" value="' .
		    $session->get("width") . '">' . "\n" .
		    '<input type="hidden" name="heigth" value="' .
		    $session->get("heigth") . '">';
	}

	if ($hidden) {
		echo $hidden;
	}
?>
   </table>
  </form>
 </td>
</tr>
</table>

<?php
	$layout = $session->get("layout");

	if ($layout == 'default') {
		$layout = '';
	}

	$l = new Layout($layout);

	// get machines
	$gts = $l->getgrouptitles();

	$n = count($gts);

	if ($n > 1) {
		echo '<div class="groups" width="100%">', "\n";

		for ($i = 0; $i < $n; $i++) {
			echo '<a href="index1.php#' . $gts[$i] . '">' .
			    $gts[$i] . '</a>';

			if ($i != $n - 1) {
				echo ' || ';
			}
		}

		echo "</div>\n";
	}
?>

<?php
	$l->render($session);
?>

<div class="copyright">Copyright &copy; 2003-2005 Willem Dijkstra,
design: Holop Ferenc</div>

</body>
</html>
