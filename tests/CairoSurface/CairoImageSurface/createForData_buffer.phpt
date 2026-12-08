--TEST--
Cairo\Surface\Image::createForData() keeps inside its own buffer
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
/* more data than stride*height: must be cut off, not written past the buffer */
$big = Cairo\Surface\Image::createForData(str_repeat(chr(0xAA), 100000), Cairo\Surface\ImageFormat::ARGB32, 4, 4);
var_dump(strlen($big->getData()));
var_dump(bin2hex(substr($big->getData(), 0, 8)));

/* less data than stride*height: the rest must be zero, never old heap content */
$small = Cairo\Surface\Image::createForData('', Cairo\Surface\ImageFormat::ARGB32, 8, 8);
var_dump(strlen($small->getData()));
var_dump(trim(bin2hex($small->getData()), '0') === '');
?>
--EXPECTF--
int(64)
string(16) "aaaaaaaaaaaaaaaa"
int(256)
bool(true)
