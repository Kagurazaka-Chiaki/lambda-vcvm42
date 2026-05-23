.class public merge_sort
.super java/lang/Object

; standard class static initializer 
.method static <clinit>()V


; set limits used by this method
.limit locals 0
.limit stack 0
  return
.end method

; standard constructor initializer 
.method public <init>()V
.limit stack 1
.limit locals 1
  aload_0
  invokespecial java/lang/Object/<init>()V
  return
.end method

.method merge([I[IIII)V
L1:
.var 0 is this Lmerge_sort; from L1 to L0
.var 1 is a [I from L1 to L0
.var 2 is tmp [I from L1 to L0
.var 3 is left I from L1 to L0
.var 4 is mid I from L1 to L0
.var 5 is right I from L1 to L0
.var 6 is i I from L1 to L0
.var 7 is j I from L1 to L0
.var 8 is k I from L1 to L0
  ; local i
  iload_3
  istore 6
  ; local j
  iload 4
  iconst_1
  iadd
  istore 7
  ; local k
  iload_3
  istore 8
L2:
  iload 6
  iload 4
  if_icmple L3
  iconst_0
  goto L4
L3:
  iconst_1
L4:
  ifeq L5
  iload 7
  iload 5
  if_icmple L6
  iconst_0
  goto L7
L6:
  iconst_1
L7:
  ifeq L5
  iconst_1
  goto L8
L5:
  iconst_0
L8:
  ifeq L9
  aload_1
  iload 6
  iaload
  aload_1
  iload 7
  iaload
  if_icmple L10
  iconst_0
  goto L11
L10:
  iconst_1
L11:
  ifeq L12
  aload_2
  iload 8
  aload_1
  iload 6
  iaload
  dup_x2
  iastore
  pop
  iload 6
  iconst_1
  iadd
  dup
  istore 6
  pop
  goto L13
L12:
  aload_2
  iload 8
  aload_1
  iload 7
  iaload
  dup_x2
  iastore
  pop
  iload 7
  iconst_1
  iadd
  dup
  istore 7
  pop
L13:
  iload 8
  iconst_1
  iadd
  dup
  istore 8
  pop
  goto L2
L9:
L14:
  iload 6
  iload 4
  if_icmple L15
  iconst_0
  goto L16
L15:
  iconst_1
L16:
  ifeq L17
  aload_2
  iload 8
  aload_1
  iload 6
  iaload
  dup_x2
  iastore
  pop
  iload 6
  iconst_1
  iadd
  dup
  istore 6
  pop
  iload 8
  iconst_1
  iadd
  dup
  istore 8
  pop
  goto L14
L17:
L18:
  iload 7
  iload 5
  if_icmple L19
  iconst_0
  goto L20
L19:
  iconst_1
L20:
  ifeq L21
  aload_2
  iload 8
  aload_1
  iload 7
  iaload
  dup_x2
  iastore
  pop
  iload 7
  iconst_1
  iadd
  dup
  istore 7
  pop
  iload 8
  iconst_1
  iadd
  dup
  istore 8
  pop
  goto L18
L21:
  iload_3
  dup
  istore 8
  pop
L22:
  iload 8
  iload 5
  if_icmple L23
  iconst_0
  goto L24
L23:
  iconst_1
L24:
  ifeq L25
  aload_1
  iload 8
  aload_2
  iload 8
  iaload
  dup_x2
  iastore
  pop
  iload 8
  iconst_1
  iadd
  dup
  istore 8
  pop
  goto L22
L25:
L0:
  return

; set limits used by this method
.limit locals 9
.limit stack 5
.end method

.method sortRange([I[III)V
L1:
.var 0 is this Lmerge_sort; from L1 to L0
.var 1 is a [I from L1 to L0
.var 2 is tmp [I from L1 to L0
.var 3 is left I from L1 to L0
.var 4 is right I from L1 to L0
.var 5 is mid I from L1 to L0
  ; local mid
  iload_3
  iload 4
  if_icmplt L2
  iconst_0
  goto L3
L2:
  iconst_1
L3:
  ifeq L4
  iload_3
  iload 4
  iadd
  iconst_2
  idiv
  dup
  istore 5
  pop
  aload_0
  aload_1
  aload_2
  iload_3
  iload 5
  invokevirtual merge_sort/sortRange([I[III)V
  aload_0
  aload_1
  aload_2
  iload 5
  iconst_1
  iadd
  iload 4
  invokevirtual merge_sort/sortRange([I[III)V
  aload_0
  aload_1
  aload_2
  iload_3
  iload 5
  iload 4
  invokevirtual merge_sort/merge([I[IIII)V
L4:
L0:
  return

; set limits used by this method
.limit locals 6
.limit stack 6
.end method

.method printIntArray([II)V
L1:
.var 0 is this Lmerge_sort; from L1 to L0
.var 1 is a [I from L1 to L0
.var 2 is n I from L1 to L0
.var 3 is i I from L1 to L0
  ; local i
  iconst_0
  dup
  istore_3
  pop
L2:
  iload_3
  iload_2
  if_icmplt L3
  iconst_0
  goto L4
L3:
  iconst_1
L4:
  ifeq L5
  aload_1
  iload_3
  iaload
  invokestatic EVC/lang/System/putInt(I)V
  ldc " "
  invokestatic EVC/lang/System/putString(Ljava/lang/String;)V
L6:
  iload_3
  iconst_1
  iadd
  dup
  istore_3
  pop
  goto L2
L5:
  invokestatic EVC/lang/System/putLn()V
L0:
  return

; set limits used by this method
.limit locals 4
.limit stack 2
.end method

.method public static main([Ljava/lang/String;)V
L1:
.var 0 is argv [Ljava/lang/String; from L1 to L0
.var 1 is vc$ Lmerge_sort; from L1 to L0
.var 2 is a [I from L1 to L0
.var 3 is tmp [I from L1 to L0
  new merge_sort
  dup
  invokenonvirtual merge_sort/<init>()V
  astore_1
  ; local a
  bipush 6
  newarray int
  astore_2
  aload_2
  iconst_0
  iconst_5
  iastore
  aload_2
  iconst_1
  iconst_1
  iastore
  aload_2
  iconst_2
  iconst_4
  iastore
  aload_2
  iconst_3
  iconst_2
  iastore
  aload_2
  iconst_4
  bipush 8
  iastore
  aload_2
  iconst_5
  iconst_3
  iastore
  ; local tmp
  bipush 6
  newarray int
  astore_3
  aload_1
  aload_2
  bipush 6
  invokevirtual merge_sort/printIntArray([II)V
  aload_1
  aload_2
  aload_3
  iconst_0
  iconst_5
  invokevirtual merge_sort/sortRange([I[III)V
  aload_1
  aload_2
  bipush 6
  invokevirtual merge_sort/printIntArray([II)V
  return
L0:
  return

; set limits used by this method
.limit locals 4
.limit stack 5
.end method

