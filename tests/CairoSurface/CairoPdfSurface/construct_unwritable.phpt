--TEST--
new Cairo\Surface\Pdf throws when the file cannot be opened
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
try {
    @new Cairo\Surface\Pdf(__DIR__ . '/does/not/exist/x.pdf', 10, 10);
} catch (Cairo\Exception $e) {
    echo get_class($e), ': ', $e->getMessage(), PHP_EOL;
}
echo 'still alive', PHP_EOL;
?>
--EXPECTF--
Cairo\Exception: Could not open '%s'
still alive
