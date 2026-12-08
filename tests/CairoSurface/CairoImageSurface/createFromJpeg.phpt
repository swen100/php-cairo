--TEST--
Cairo\Surface\Image::createFromJpeg() from a file, a stream and broken data
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
if (!in_array('JPEG', Cairo::availableSurfaces())) {
    die('skip - JPEG support not available');
}
?>
--FILE--
<?php
$file = __DIR__ . '/createFromJpeg.jpg';
(new Cairo\Surface\Image(Cairo\Surface\ImageFormat::RGB24, 8, 6))->writeToJpeg($file);

$s = Cairo\Surface\Image::createFromJpeg($file);
var_dump($s->getWidth(), $s->getHeight());

$fp = fopen($file, 'rb');
$s = Cairo\Surface\Image::createFromJpeg($fp);
fclose($fp);
var_dump($s->getWidth());

/* libjpeg's default error handler calls exit(); a broken file must throw instead */
file_put_contents($file, 'not a jpeg');
try {
    Cairo\Surface\Image::createFromJpeg($file);
} catch (Cairo\Exception $e) {
    echo "broken file rejected\n";
}
echo "survived\n";
?>
--CLEAN--
<?php
@unlink(__DIR__ . '/createFromJpeg.jpg');
?>
--EXPECT--
int(8)
int(6)
int(8)
broken file rejected
survived
