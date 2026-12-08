--TEST--
Cairo\Context->selectFontFace() rejects values outside the enums
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
$context = new Cairo\Context(new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 10, 10));

try {
    $context->selectFontFace('sans-serif', 99);
} catch (TypeError $e) {
    echo $e->getMessage(), PHP_EOL;
}

try {
    $context->selectFontFace('sans-serif', Cairo\FontSlant::NORMAL, 99);
} catch (TypeError $e) {
    echo $e->getMessage(), PHP_EOL;
}
?>
--EXPECT--
Value 99 provided is not a const in enum Cairo\FontSlant
Value 99 provided is not a const in enum Cairo\FontWeight
