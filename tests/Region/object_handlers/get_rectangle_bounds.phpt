--TEST--
Cairo\Region->getRectangle() rejects indexes below 1
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
$region = new Cairo\Region(new Cairo\Rectangle(0, 0, 100, 100));

/* counting starts at 1 - everything below that is out of range */
var_dump($region->getRectangle(0));
var_dump($region->getRectangle(-1));
var_dump($region->getRectangle(-1000));
var_dump($region->getRectangle(2));
var_dump($region->getRectangle(1) instanceof Cairo\Rectangle);
?>
--EXPECTF--
bool(false)
bool(false)
bool(false)
bool(false)
bool(true)
