=============
Creating Mods
=============

Getting Started
===============

.. note:: The developer exprience is currently quite rough and will improve in
   the future.
   
   Additionally, if you want to develop for PC, please note that you will have
   to take extra steps that are not yet shown here.

As far as prerequsites go, please install any version of the Android NDK, and
optionally add the NDK to your path.

To automatically generate the basic structure of a mod project, open a terminal
in an empty directory where you wish to store your project, then use the
YipLoader SDK to generate a project:

.. code:: sh
   
   # yipsdktool must be in your PATH; if it isn't, put the YipLoader/bin folder in your PATH
   $ python yipsdktool create

You will be asked for some basic information about your mod, then your mod files
will be generated.

Structures
==========

.. c:struct:: YipBuffer

   Provides a structured way of storing and passing byte buffers to and from functions.

   .. c:member:: size_t size
   
   Size of the data, in bytes.
   
   .. c:member:: uint8_t *data
   
   The data as a byte pointer

   .. note:: If :c:member:`data` is ``NULL``, then :c:member:`size` must be zero. 
   
   .. c:macro:: YipDestroyBuffer(BUFFER)
      
      Calls ``free(BUFFER.data)``, destroying a dynamically allocated buffer.

.. c:struct:: YipModInfo

   Structure which describes metadata about a mod. This is mainly used in
   ``mod_info.c`` to describe information about your mod, for example::
   
      YipModInfo mod_info = {
         .name = "Sprite Sheet Extender",
         .author = "KD",
         .description = "Extends the spritesheet from 64 to 256 tiles",
         .game = "smashhit",
         .version = 1,
         .assumes = &yiploader_version,
         .conflicts = NULL,
      };
   
   When using a mod structure as a predicate (e.g. used to compare against for
   the purposes of dependency and conflict checking) it can be a partial mod
   info structure: that is, not all fields need to be specified and can be NULL,
   in which case they are treated as a wildcard.
   
   The assumes and conflicts fields are linked lists of partial mod structures
   describing mods that the current mod depends upon or conflicts with the
   presence of, respectively. Note that the current version of YipLoader does
   not try to load mods in the correct order or check for conflicts, so these
   currently only exist for the sake of forwards compatibility. 
   
   .. c:member:: const char *name
   
      Name of your mod as any string. Make sure it stays consistent across versions.
   
   .. c:member:: const char *author
   
      Informal author name
   
   .. c:member:: const char *description
   
      Informal description of what your mod does
   
   .. c:member:: const char *game
   
      The game your mod is for, or ``NULL`` if it is for all games
   
   .. c:member:: uint32_t version
      
      The version of your mod, represented as a 32-bit integer.
   
   .. c:member:: YipModInfo *assumes
      
      List of partial mod infos that this mod depends on
   
   .. c:member:: YipModInfo *conflicts
   
      List of partial mod infos that this mod conflicts with
   
   .. c:member:: YipModInfo *next
      
      .. version-removed:: 0.2.0
         
         YipLoader now keeps an array of pointers to :struct:`YipModInfo`
         structures, making the linked list unneeded. This space could be reused
         in the future for book-keeping purposes.

   .. note:: This structure may contain more fields; however, they are internal
             to YipLoader and should generally not be accessed by mods.

.. c:struct:: YipModInit
   
   This structure contains various information that a mod might like to know,
   like the ``android_app`` struct and the Leaf instance used to load the game.
   A pointer to a dynamically allocated structure of this type is passed to
   ``mod_init()`` and can be safely kept around as it is not freed by YipLoader.
   
   .. c:member:: struct android_app *app
      
      Pointer to the app's ``android_app`` structure. On PC, this may be mostly
      NULL pointers according to the compatibility module's needs.
   
   .. c:member:: Leaf *leaf
      
      The Leaf instance used to load the main game.
   
   .. c:member:: uint32_t loader_version
      
      An integer encoding the version of YipLoader in use.
   
   .. c:member:: uint32_t flags
      
      A reserved flags field. This is currently unused and will be set to zero.

.. c:enum:: YipMemoryRegion
   
   Name given to a region of memory with special properties
   
   .. c:enumerator:: YIP_MEMORY_REGION_PRE_SEGMENT
      
      Region of memory just before the ELF data, usually coming before the
      program text (code) segment.
   
   .. c:enumerator:: YIP_MEMORY_REGION_POST_SEGMENT
      
      Region of memory just after the ELF data, usually after the data segment.

Function Types
==============

.. note:: You will probably never need to use these types directly.

.. c:type:: int (*YipModInitFunc)(YipModInit *info)
   
   This is the interface of the ``mod_init()`` function. This is a function which,
   if present in your mod, will be called once on game startup.

.. c:type:: void (*YipModDestroyFunc)(void)
   
   This is the interface to the mod destroy function. Currently, it is unused,
   but in the future it is planned that YipLoader will attempt to call
   ``mod_destroy()`` for every mod just before the game exits.

Functions
=========

Hooking
-------

.. c:function:: void *YipLookupSymbol(const char *symbol)
   
   Finds the loaded address of the named symbol for the main game binary and
   returns it. If it isn't found, this returns ``NULL``.
   
   :param symbol: The symbol name to lookup
   :returns: Pointer to the object named by the symbol
   :retval NULL: When the symbol is not found

.. c:function:: void *YipHookFunction(const char *symbol, void *hook, bool replace)

   This creates a hook or replacement for the function with the given symbol
   name. The hook argument should be a pointer to a function that implements the
   same interface (i.e. arguments and return values) as the original function
   and wraps or replaces it.

   When replace is false, a special function pointer is returned which can be
   called to invoke the original function. When it is true, however, the
   original function is assumed to be totally replaced by the hook and is no
   longer accessable; in that case, hook itself is returned.

   When hooking fails, this function returns NULL.
   
   :param symbol: The symbol name associated with the function to hook or replace
   :param hook: The function which hooks or replaces the original function
   :param replace: :c:expr:`true` when the original function does not need to be
                   called, or :c:expr:`false` when the original function needs to
                   be called and a pointer to call it returned on success
   :returns: A pointer by which the original function may be called, if it has
             not be replaced, in which case this is the result of the symbol lookup.
   :retval NULL: On any failure
   :retval non-NULL: On success
   
.. c:function:: void *YipHookFunctionAt(size_t vaddr, void *hook, bool replace)
   
   This is the same as :c:func:`YipHookFunction`, except it takes the virtual
   address instead of a symbol name.
   
   .. warning:: It's not recommended to use this unless you are hooking a static
                function. Using symbols names is more compatible across old and
                new versions of a binary, and thus makes it easier to port your
                mod to new (or old) versions of games as required.
   
.. c:function:: void *YipHookFunctionPointer(void *funcptr, void *hook, bool replace)
   
   This is the same as :c:func:`YipHookFunction`, except it takes a raw function
   pointer instead of a symbol name.
   
   .. warning:: For the same reasons as :func:`YipHookFunctionAt`, it's usually
                recommended to use symbol names instead of raw function pointers.
                **However**, there are some cases (such as with callback
                functions in ABI-stable OS structures) where the function pointer
                is actually the more portable way of hooking a function, and
                thus we provide this function.

.. c:function:: bool YipDetourFunction(YipDetour *self, const char *symbol, void *detour)
   
   Creates a replacement for the function identified by :expr:`symbol` which can
   be installed and uninstalled freely. By making careful use of the installing
   and uninstalling of the detour, you can use this as a form of function hook.
   
   The detour argument should be a pointer to a function that implements the
   same interface (i.e. arguments, return values, and calling convention) as the
   original function.
   
   :param self: Pointer to a YipDetour structure which contains information
                needed to install and uninstall the detour
   :param symbol: Symbol name of the function to detour
   :param detour: The function which replaces the original function
   :returns: An boolean indicating success if true

.. c:function:: bool YipDetourFunctionAt(YipDetour *self, size_t vaddr, size_t funcsize, void *detour)
   
   This is the same as :c:func:`YipDetourFunction`, except it takes the virtual
   address instead of a symbol name. Note that unlike the hook interface, you
   must pass in the size of the function in bytes to ensure it can be hooked
   safely.
   
   .. warning:: See the warning on :func:`YipHookFunctionAt`, which also applies here.

.. c:function:: bool YipDetourFunctionPointer(YipDetour *self, void *funcptr, size_t funcsize, void *detour)
   
   This is the same as :c:func:`YipDetourFunction`, except it takes a raw
   function pointer instead of a symbol name. Note that unlike the hook
   interface, you must pass in the size of the function in bytes to ensure it
   can be hooked safely.
   
   .. warning:: See the warning on :func:`YipHookFunctionPointer`, which also applies here.

.. c:function:: void YipDetourSwap(YipDetour *self)
   
   Toggle the detour on and off. The default state for a detour is to be on.

.. c:function:: void *YipHookPLT(const char *symbol, void *hook)
   
   Hook the Procedure Linkage Table entry for the given symbol. This has the
   effect of redirecting all references to the given symbol to the given hook.
   
   :param symbol: Symbol name of function to hook
   :param hook: Function that will be called instead of the original
   :returns: Pointer to the original function in the PLT, or NULL if hooking was
             not successful

Patching
--------

.. c:function:: bool YipPatch(size_t vaddr, YipBuffer buffer)

   Patch a specific chunk of memory, given the buffer to replace it with and the
   virtual address of that chunk. The chunk of memory must be within the game
   binary and is given relative to the ELF virtual base address.
   
   .. tip:: If what you are doing is possible using hooks, please use them
            instead as they tend to be more version-agnostic and don't break as
            much between upgrades.
   
   .. seealso::
      
      :c:func:`YipPatchv2`
         Which optionally allows retrieving the original data
   
.. c:function:: bool YipPatchv2(size_t vaddr, YipBuffer buffer, YipBuffer *original)
   
   Patch a specific chunk of memory, given the buffer to replace it with and the
   virtual address of that chunk, and optionally copy the original data of that
   chunk of memory into a buffer. The chunk of memory must be within the game
   binary and is given relative to the ELF virtual base address.
   
   :param vaddr: Virtual address where the patch starts
   :param buffer: Buffer containing data to write there
   :param original: Optional buffer to return the original bytes in
   :returns: Boolean indicating success
   
   .. tip:: If what you are doing is possible using hooks, please use them
            instead as they tend to be more version-agnostic and don't break as
            much between upgrades. 
   
   .. important:: If ``original`` points to a buffer, it should be freed
                  using :c:macro:`YipDestroyBuffer`.

Memory Allocation
-----------------

.. c:function:: void *YipAllocate(YipMemoryRegion region, size_t size)
   
   Allocate memory of *at least* the given size in one of the special regions,
   returning a pointer to the start of the newly allocated block.
   
   You should be careful not to allocate too much in these spaces since the
   special block is usually only a few tens of kilobytes in size and is shared
   across all mods.
   
   :param region: Region of memory to allocate inside of
   :param size: Minimum size for the allocated block; it may be more
   :returns: Pointer to the newly allocated block of memory
   :retval NULL: When allocation fails (probably due to running out of space)
   
   .. note:: Currently, there is no way to deallocate this memory, since we use
             a linear allocator.
