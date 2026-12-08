--TEST--
Cairo\Surface->writeToPng() throws when the file cannot be opened
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
$surface = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 4, 4);

try {
    @$surface->writeToPng(__DIR__ . '/does/not/exist/x.png');
} catch (Cairo\Exception $e) {
    echo get_class($e), ': ', $e->getMessage(), PHP_EOL;
}
echo 'still alive', PHP_EOL;
?>
--EXPECTF--
Cairo\Exception: Could not open '%s'
still alive
