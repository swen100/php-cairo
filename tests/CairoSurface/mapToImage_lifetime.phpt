--TEST--
Cairo\Surface->mapToImage() images are freed once, by cairo
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
$surface = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 20, 20);
$rect = new Cairo\Rectangle(0, 0, 10, 10);

/* unmapping twice must not free the image twice */
$image = $surface->mapToImage($rect);
$surface->unmapImage($image);
try {
    $surface->unmapImage($image);
} catch (Cairo\Exception $e) {
    echo "second unmap rejected\n";
}

/* only a mapped image may be unmapped */
try {
    $surface->unmapImage(new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 5, 5));
} catch (Cairo\Exception $e) {
    echo $e->getMessage(), PHP_EOL;
}

/* dropping a mapped image without unmapping must not destroy it behind cairo's back */
$image = $surface->mapToImage($rect);
unset($image);
unset($surface);
echo "survived\n";
?>
--EXPECT--
second unmap rejected
Cairo\Surface::unmapImage() expects parameter 1 to be a surface returned by Cairo\Surface::mapToImage()
survived
