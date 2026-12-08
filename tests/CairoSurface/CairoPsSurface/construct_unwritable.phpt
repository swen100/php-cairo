--TEST--
new Cairo\Surface\Ps throws when the file cannot be opened
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
try {
    @new Cairo\Surface\Ps(__DIR__ . '/does/not/exist/x.ps', 10, 10);
} catch (Cairo\Exception $e) {
    echo get_class($e), ': ', $e->getMessage(), PHP_EOL;
}
echo 'still alive', PHP_EOL;
?>
--EXPECTF--
Cairo\Exception: Could not open '%s'
still alive
