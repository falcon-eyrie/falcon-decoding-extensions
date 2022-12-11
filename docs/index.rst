.. raw:: html

    <style>
        .row {clear: both}
        .row h2  {border-bottom: 1px solid gray;}

        .column img {border: 1px solid gray;}

        @media only screen and (min-width: 1000px),
               only screen and (min-width: 500px) and (max-width: 768px){

            .column {
                padding-left: 20px;
                padding-right: 20px;
                float: left;
            }

            .column3  {
                padding-left: 70px;
                padding-right: 20px;
                width: 30%;
                float: center;
            }

            .column2  {
                width: 49%;
            }
        }

    </style>


Documentation for Falcon Decoding Extensions
============================================

:Release: |release|
:Date: |today|


Falcon is a software for real-time processing of neural signals to enable
short-latency closed-loop feedback in experiments that try to causally link
neural activity to behavior.
The main use-case for this extension is to do clusterless spatial decoding using the py-compressed-kde library.

This extension does not work as standalone and needs to be integrated with `Falcon <https://falcon-core.readthedocs.io>`_.



.. rst-class:: clearfix row

********
Overview
********

.. rst-class:: clearfix row

.. rst-class:: column column3

|lib|
.....

**`Py-compressed-kde library <http://py-compressed-kde.readthedocs.io>`_ <**

.. rst-class:: column column3


|processor|
...........

**Processors**


.. rst-class:: column column3

|resource|
..........

**Resources & Use-case**: Available Graphs and filters

.. rst-class:: clearfix row

******************
Indices and tables
******************

* `Reference API <api/library_root.html>`_
* `Content table <content_table.html>`_
* :ref:`search`


.. toctree::
   :maxdepth: 2
   :hidden:

   content_table
   processors
   resource
   api/library_root

.. |lib| image:: icons/lib.svg
         :width: 120
         :align: middle
         :alt: image to go in the library
         :target: http://py-compressed-kde.readthedocs.io



.. |resource| image:: icons/resource.svg
         :width: 120
         :align: middle
         :alt: image to go in the resource section
         :target: resource.html

.. |processor| image:: icons/processors.svg
         :width: 120
         :align: middle
         :alt: image to go in the processors section
         :target: processors.html
