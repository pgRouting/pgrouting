:file: This file is part of the pgRouting project.
:copyright: Copyright (c) 2026-2026 pgRouting developers
:license: Creative Commons Attribution-Share Alike 3.0 https://creativecommons.org/licenses/by-sa/3.0

.. index::
   single: Planar Family ; pgr_makeMaximalPlanar - Experimental
   single: makeMaximalPlanar - Experimental on v4.1

|

``pgr_makeMaximalPlanar`` - Experimental
===============================================================================

``pgr_makeMaximalPlanar`` — Returns the set of edges needed to make each
connected component of a planar graph maximal planar.

.. include:: experimental.rst
   :start-after: warning-begin
   :end-before: end-warning

.. rubric:: Availability

.. rubric:: Version 4.1.0

* New experimental function.


Description
-------------------------------------------------------------------------------

``pgr_makeMaximalPlanar`` identifies the missing edges that need to be added to each
connected component of an existing planar graph to make those components maximal planar,
while ensuring the graph remains planar.

A planar graph is considered **maximal planar** (or triangulated) if no additional
edge can be added to it without losing its planarity.
A planar graph is one that can be drawn in two-dimensional space with no two of
its edges crossing.
A maximal planar graph with :math:`|V| \geq 3` vertices has :math:`3|V| - 6` edges
and every face of its drawing, including the outer face, is a triangle.

The main characteristics are:

* Works for undirected graphs.
* If the graph is not connected it will treat each component as an individual
  graph.

  * Run :doc:`pgr_makeConnected` to connect all components.

* When the graph is not planar it will emit an ``ERROR``

  * Run :doc:`pgr_isPlanar` first.

* Loops and parallel edges are removed.

  * All vertices are kept.

* Costs are ignored.

* Results:

  * Returns a list of all new edges needed to make maximal planar graphs out of
    each connected component.
  * Empty results when the graph is already maximal planar.
  * Components with less than 3 vertices are already maximal planar.

* Running time: :math:`O(|V| + |E| + R \log R)` for each component

  * :math:`R` is the number of returned edges.

|Boost| Boost Graph Inside

Signatures
-------------------------------------------------------------------------------

.. admonition:: \ \
   :class: signatures

   | pgr_makeMaximalPlanar(`Edges SQL`_)

   | Returns set of |result-component-make|
   | OR EMPTY SET


:example: List of edges that are needed to make the graph maximal planar.

.. literalinclude:: makeMaximalPlanar.queries
   :start-after: -- q1
   :end-before: -- q2

Sample graph after adding the 17 new edges (in red).

.. graphviz::

   graph G {
      node [color=cyan;shape=circle;style=filled;width=0.3;fixedsize=true;fontsize=8];
      1 [pos="1.8,0.3!"];
      2 [pos="0,4.3!"];
      3 [pos="2.7,0.6!"];
      4 [pos="0.9,4.3!"];
      5 [pos="1.1,0.8!"];
      6 [pos="0,0!"];
      7 [pos="5,0!"];
      8 [pos="3.3,2.2!"];
      9 [pos="3.9,0.8!"];
      10 [pos="1.4,1.8!"];
      11 [pos="2.1,1.2!"];
      12 [pos="3.2,1.4!"];
      13 [pos="4.1,4.3!"];
      14 [pos="5,4.3!"];
      15 [pos="2.2,2.7!"];
      16 [pos="2.5,1.9!"];
      17 [pos="2.5,4.3!"];
      1 -- 3;
      3 -- 7;
      5 -- 6;
      6 -- {7, 10};
      7 -- {8, 11};
      8 -- {9, 12};
      10 -- {11, 15};
      11 -- {12, 16};
      12 -- 17;
      15 -- 16;
      16 -- 17;
      2 -- 4;
      13 -- 14;
      1 -- {5, 6, 7, 10, 11} [color=red];
      3 -- 11 [color=red];
      5 -- 10 [color=red];
      6 -- 17 [color=red];
      7 -- {9, 17} [color=red];
      8 -- 17 [color=red];
      9 -- {11, 12} [color=red];
      10 -- 17 [color=red];
      11 -- 15 [color=red];
      12 -- 16 [color=red];
      15 -- 17 [color=red];
   }

When a graph contains multiple disconnected components, each component
is processed independently. Components (2,4) and (13,14) have only 2 vertices,
so they are already maximal planar and require no new edges.

Parameters
-------------------------------------------------------------------------------

.. include:: pgRouting-concepts.rst
   :start-after: only_edge_param_start
   :end-before: only_edge_param_end

Inner Queries
-------------------------------------------------------------------------------

Edges SQL
...............................................................................

.. include:: pgRouting-concepts.rst
    :start-after: basic_edges_sql_start
    :end-before: basic_edges_sql_end

Result columns
-------------------------------------------------------------------------------

Returns set of |result-component-make|

.. list-table::
   :width: 81
   :widths: auto
   :header-rows: 1

   * - Column
     - Type
     - Description
   * - ``seq``
     - ``BIGINT``
     - Sequential value starting from **1**.
   * - ``start_vid``
     - ``BIGINT``
     - Identifier of the first end point vertex of the edge.
   * - ``end_vid``
     - ``BIGINT``
     - Identifier of the second end point vertex of the edge.

Additional Examples
-------------------------------------------------------------------------------

:Example: 5-vertex cycle graph.

Create a 5-vertex cycle graph.

.. graphviz::

   graph G {
      node [color=cyan;shape=circle;style=filled;width=0.3;fixedsize=true;fontsize=8];
      1 [pos="0,0!"];
      2 [pos="2.4,0!"];
      3 [pos="0.9,0.4!"];
      4 [pos="1.3,1.2!"];
      5 [pos="1.2,2.1!"];
      1 -- 2 -- 3 -- 4 -- 5 -- 1;
   }


.. literalinclude:: makeMaximalPlanar.queries
   :start-after: -- q2
   :end-before: -- q3

Get the edges needed to have a maximal planar graph.

.. literalinclude:: makeMaximalPlanar.queries
   :start-after: -- q3
   :end-before: -- q4

Adding the edges to the graph

.. graphviz::

   graph G {
      node [color=cyan;shape=circle;style=filled;width=0.3;fixedsize=true;fontsize=8];
      1 [pos="0,0!"];
      2 [pos="2.4,0!"];
      3 [pos="0.9,0.4!"];
      4 [pos="1.3,1.2!"];
      5 [pos="1.2,2.1!"];
      1 -- 2 -- 3 -- 4 -- 5 -- 1;
      1 -- {3, 4} [color=red];
      2 -- {4, 5} [color=red];
   }

See Also
-------------------------------------------------------------------------------

* :bgl:`Boost: make_maximal_planar <algorithms/planar/make_maximal_planar.html>`
* :doc:`sampledata`

.. rubric:: Indices and tables

* :ref:`genindex`
* :ref:`search`
