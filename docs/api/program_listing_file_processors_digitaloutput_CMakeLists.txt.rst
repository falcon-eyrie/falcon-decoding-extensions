
.. _program_listing_file_processors_digitaloutput_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_digitaloutput_CMakeLists.txt>` (``processors/digitaloutput/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   add_library( digitaloutput "digitaloutput.cpp")
   target_link_libraries( digitaloutput dio utilities)
