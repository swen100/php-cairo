--TEST--
new Cairo\Surface\Pdf survives the caller closing the stream
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
$file = __DIR__ . '/closedstream.pdf';
$fp = fopen($file, 'wb');
$surface = new Cairo\Surface\Pdf($fp, 100, 100);

/* the caller closes the handle while cairo still holds the surface */
fclose($fp);

$context = new Cairo\Context($surface);
$context->rectangle(10, 10, 50, 50);
$context->fill();
unset($context, $surface);
echo 'still alive', PHP_EOL;
@unlink($file);
?>
--EXPECTF--
still alive
