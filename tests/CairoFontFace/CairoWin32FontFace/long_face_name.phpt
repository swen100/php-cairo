--TEST--
Cairo\FontFace\Win32::__construct() with an over-long lfFaceName
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
if (!class_exists('\\Cairo\\FontFace\\Win32'))
	die('skip - Cairo\FontFace\Win32 class not available');
?>
--FILE--
<?php
/* lfFaceName holds LF_FACESIZE (32) chars - a longer name must be cut, not written past the buffer */
$f = new Cairo\FontFace\Win32(['lfFaceName' => str_repeat('A', 400)]);
var_dump($f instanceof Cairo\FontFace\Win32);
echo "survived\n";
?>
--EXPECT--
bool(true)
survived
