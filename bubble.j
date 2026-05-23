.class public bubble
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

.method printIntArray([II)V
L1:
.var 0 is this Lbubble; from L1 to L0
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

.method bubbleSort([II)V
L1:
.var 0 is this Lbubble; from L1 to L0
.var 1 is a [I from L1 to L0
.var 2 is n I from L1 to L0
.var 3 is lcv I from L1 to L0
.var 4 is limit I from L1 to L0
.var 5 is temp I from L1 to L0
.var 6 is lastChange I from L1 to L0
  ; local lcv
  ; local limit
  iload_2
  iconst_1
  isub
  istore 4
  ; local temp
  ; local lastChange
L2:
  iload 4
  iconst_0
  if_icmpne L3
  iconst_0
  goto L4
L3:
  iconst_1
L4:
  ifeq L5
  iconst_0
  dup
  istore 6
  pop
  iconst_0
  dup
  istore_3
  pop
L6:
  iload_3
  iload 4
  if_icmplt L7
  iconst_0
  goto L8
L7:
  iconst_1
L8:
  ifeq L9
  aload_1
  iload_3
  iaload
  aload_1
  iload_3
  iconst_1
  iadd
  iaload
  if_icmpgt L10
  iconst_0
  goto L11
L10:
  iconst_1
L11:
  ifeq L12
  aload_1
  iload_3
  iaload
  dup
  istore 5
  pop
  aload_1
  iload_3
  aload_1
  iload_3
  iconst_1
  iadd
  iaload
  dup_x2
  iastore
  pop
  aload_1
  iload_3
  iconst_1
  iadd
  iload 5
  dup_x2
  iastore
  pop
  iload_3
  dup
  istore 6
  pop
L12:
L13:
  iload_3
  iconst_1
  iadd
  dup
  istore_3
  pop
  goto L6
L9:
  iload 6
  dup
  istore 4
  pop
  goto L2
L5:
L0:
  return

; set limits used by this method
.limit locals 7
.limit stack 5
.end method

.method public static main([Ljava/lang/String;)V
L1:
.var 0 is argv [Ljava/lang/String; from L1 to L0
.var 1 is vc$ Lbubble; from L1 to L0
.var 2 is x [I from L1 to L0
.var 3 is hmny I from L1 to L0
.var 4 is who I from L1 to L0
.var 5 is where I from L1 to L0
  new bubble
  dup
  invokenonvirtual bubble/<init>()V
  astore_1
  ; local x
  bipush 10
  newarray int
  astore_2
  aload_2
  iconst_0
  iconst_3
  iastore
  aload_2
  iconst_1
  bipush 10
  iastore
  aload_2
  iconst_2
  iconst_1
  iastore
  aload_2
  iconst_3
  iconst_5
  iastore
  aload_2
  iconst_4
  bipush 8
  iastore
  aload_2
  iconst_5
  iconst_0
  iastore
  aload_2
  bipush 6
  bipush 20
  iastore
  aload_2
  bipush 7
  iconst_1
  iastore
  aload_2
  bipush 8
  iconst_4
  iastore
  aload_2
  bipush 9
  bipush 100
  iastore
  ; local hmny
  bipush 10
  istore_3
  ; local who
  ; local where
  ldc "The array was: \n"
  invokestatic EVC/lang/System/putStringLn(Ljava/lang/String;)V
  aload_1
  aload_2
  iload_3
  invokevirtual bubble/printIntArray([II)V
  aload_1
  aload_2
  iload_3
  invokevirtual bubble/bubbleSort([II)V
  ldc "The sorted array is: \n"
  invokestatic EVC/lang/System/putStringLn(Ljava/lang/String;)V
  aload_1
  aload_2
  iload_3
  invokevirtual bubble/printIntArray([II)V
  return
L0:
  return

; set limits used by this method
.limit locals 6
.limit stack 3
.end method

