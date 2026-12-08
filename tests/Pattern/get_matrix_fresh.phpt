--TEST--
Cairo\Pattern->getMatrix() always asks cairo
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
$pattern = new Cairo\Pattern\Solid(1, 0, 0, 1);
$matrix = new Cairo\Matrix(1, 0, 0, 1, 0, 0);
$pattern->setMatrix($matrix);

/* changing our own object must not change what the pattern reports */
$matrix->translate(100, 50);
var_dump($pattern->getMatrix() === $matrix);
var_dump($pattern->getMatrix() instanceof Cairo\Matrix);
?>
--EXPECTF--
bool(false)
bool(true)
