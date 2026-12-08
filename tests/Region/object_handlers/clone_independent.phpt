--TEST--
Cairo\Region clone is an independent copy
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
$a = new Cairo\Region(new Cairo\Rectangle(0, 0, 10, 10));
$b = clone $a;

/* changing the clone must not change the original */
$b->unionRectangle(new Cairo\Rectangle(20, 20, 10, 10));
var_dump($a->containsPoint(25, 25));
var_dump($b->containsPoint(25, 25));

/* freeing the original must leave the clone usable */
unset($a);
var_dump($b->containsPoint(5, 5));
?>
--EXPECT--
bool(false)
bool(true)
bool(true)
