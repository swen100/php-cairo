--TEST--
new Cairo\Region() rejects an object that is not a Cairo\Rectangle
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
try {
    new Cairo\Region(new stdClass());
} catch (TypeError $e) {
    echo $e->getMessage(), PHP_EOL;
}
?>
--EXPECT--
Cairo\Region::__construct(): Argument #1 ($rectangle) must be empty, object or array of type Cairo\Rectangle.
