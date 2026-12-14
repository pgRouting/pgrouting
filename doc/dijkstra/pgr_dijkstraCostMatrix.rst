:file: This file is part of the pgRouting project.
:copyright: Copyright (c) 2016-2026 pgRouting developers
:license: Creative Commons Attribution-Share Alike 3.0 https://creativecommons.org/licenses/by-sa/3.0

.. index::
   single: Dijkstra Family ; pgr_dijkstraCostMatrix
   single: Cost Matrix Category ; pgr_dijkstraCostMatrix
   single: dijkstraCostMatrix

|

``pgr_dijkstraCostMatrix``
===============================================================================

``pgr_dijkstraCostMatrix`` - Calculates a cost matrix using :doc:`pgr_dijkstra`.

.. rubric:: Availability

* Version 4.1.0

  * New signature taking the maximum number of paths per vertex pair.

* Version 3.0.0

  * Function promoted to official.

* Version 2.3.0

  * New proposed function.

Description
-------------------------------------------------------------------------------

Using Dijkstra algorithm, calculate and return a cost matrix.

.. include:: dijkstra-family.rst
    :start-after: dijkstra_description_start
    :end-before: dijkstra_description_end

.. include:: costMatrix-category.rst
    :start-after: costMatrix_details_start
    :end-before: costMatrix_details_end

The signature with ``k`` uses :doc:`pgr_KSP` to return the costs of up to ``k``
loopless paths per pair of distinct vertices. Pairs without a path are omitted.
For an undirected graph, the cost for each path is calculated once and returned
in both directions. ``k`` must be positive.

|Boost| Boost Graph Inside

Signatures
-------------------------------------------------------------------------------

.. rubric:: Summary

.. admonition:: \ \
   :class: signatures

   pgr_dijkstraCostMatrix(`Edges SQL`_, **start vids**, [``directed``])

   | Returns set of |matrix-result|
   | OR EMPTY SET

.. admonition:: \ \
   :class: signatures

   pgr_dijkstraCostMatrix(`Edges SQL`_, **start vids**, **directed**, **k**)

   Returns set of (start_vid, end_vid, path_id, agg_cost)

:Example: Symmetric cost matrix for vertices :math:`\{5, 6, 10, 15\}` on an
          **undirected** graph

.. literalinclude:: dijkstraCostMatrix.queries
   :start-after: -- q1
   :end-before: -- q2

Parameters
-------------------------------------------------------------------------------

.. include:: costMatrix-category.rst
    :start-after: costMatrix_parameters_start
    :end-before: costMatrix_parameters_end

Optional parameters
...............................................................................

.. include:: dijkstra-family.rst
    :start-after: dijkstra_optionals_start
    :end-before: dijkstra_optionals_end

K-shortest paths parameters
...............................................................................

In the four-argument signature, ``directed`` is required. ``k`` is an
``INTEGER`` that limits the number of paths returned for each pair.

Inner Queries
-------------------------------------------------------------------------------

Edges SQL
...............................................................................

.. include:: pgRouting-concepts.rst
    :start-after: basic_edges_sql_start
    :end-before: basic_edges_sql_end

Result columns
-------------------------------------------------------------------------------

.. include:: pgRouting-concepts.rst
    :start-after: return_cost_start
    :end-before: return_cost_end

The four-argument signature adds ``path_id`` (``INTEGER``), the cost rank of the
path within its vertex pair, starting at 1. Use ``(start_vid, end_vid, path_id)``
as the unique key for storing these results in a table.

Additional Examples
-------------------------------------------------------------------------------

:Example: Use with :doc:`pgr_TSP`.

.. literalinclude:: dijkstraCostMatrix.queries
   :start-after: -- q2
   :end-before: -- q3

:Example: Return the costs of up to three paths per pair on an undirected graph.

.. code-block:: sql

   SELECT * FROM pgr_dijkstraCostMatrix(
     'SELECT id, source, target, cost, reverse_cost FROM edges',
     ARRAY[5, 6, 10, 15], directed => false, k => 3);

See Also
-------------------------------------------------------------------------------

* :doc:`dijkstra-family`
* :doc:`pgr_KSP`
* :doc:`costMatrix-category`
* :doc:`TSP-family`
* :doc:`sampledata`
* :bgl:`Boost: Dijkstra shortest paths <algorithms/shortest_paths/dijkstra_shortest_paths.html>`

.. rubric:: Indices and tables

* :ref:`genindex`
* :ref:`search`
