--TEST--
new Cairo\Surface\Pdf rejects a resource that is not a stream
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
/* a stream context is a resource too, but writing to it as a stream would corrupt memory */
try {
    new Cairo\Surface\Pdf(stream_context_create(), 100, 100);
} catch (Cairo\Exception $e) {
    echo $e->getMessage(), PHP_EOL;
}
?>
--EXPECT--
Cairo\Surface\Pdf::__construct() expects parameter 1 to be null, a (not empty) string, or an open stream resource
