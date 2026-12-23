@fmt = private constant [12 x i8] c"%s %d %llx\0A\00"
@b64 = global [176 x i64] [i64 u0x0000000000000000, i64 u0x8000000000000000, i64 u0x3FF0000000000000, i64 u0xBFF0000000000000, i64 u0x3FF0000000000001, i64 u0xBFF0000000000001, i64 u0x3FEFFFFFFFFFFFFF, i64 u0xBFEFFFFFFFFFFFFF, i64 u0x7FF0000000000000, i64 u0xFFF0000000000000, i64 u0x7FF8000000000000, i64 u0xFFF8000000000000, i64 u0x7FF4000000000000, i64 u0x0000000000000001, i64 u0x8000000000000001, i64 u0x7FEFFFFFFFFFFFFF, i64 u0xFFEFFFFFFFFFFFFF, i64 u0x3FE0000000000000, i64 u0xBFE0000000000000, i64 u0x4004000000000000, i64 u0xC004000000000000, i64 u0x4086232BDD7ABCD2, i64 u0xC086232BDD7ABCD2, i64 u0x4074000000000000, i64 u0xC074000000000000, i64 u0x3E50000000000000, i64 u0x577F981908405C15, i64 u0xB45F357D1E32D484, i64 u0x61F61E1F31B58799, i64 u0xD4393F0A35AAAF72, i64 u0x9A06C912EE9EE0B7, i64 u0xE65863378AACF589, i64 u0xDFA0779C8D18365A, i64 u0x8022BE4406F6B5A0, i64 u0x192B65E478561B9E, i64 u0x79E19693F3A2954A, i64 u0x53F7EDBB2CDFC06C, i64 u0xDE584645C60CF6A5, i64 u0xDBDD711F409930BE, i64 u0x247BF7F1DD8B4E9F, i64 u0xF257F28BE6629844, i64 u0x66F983C2BEA1B7FE, i64 u0xEE19ACBF16AFBCB4, i64 u0x276FE31805255814, i64 u0x8799D33CD1AE785E, i64 u0x3E9DC0BA09C2C861, i64 u0xCB86FF0F38971887, i64 u0x8CD84D4C714D1DC4, i64 u0x86F406F62AFCC32D, i64 u0x3B4A6D0AB9093762, i64 u0xE91A59174AE717B9, i64 u0xE0EFB73EEFE0A73F, i64 u0xBB7A813426C52586, i64 u0xC8FCE3BCC635A2C9, i64 u0x51B9D08161CDAFEF, i64 u0x1F5AFF988ADB805C, i64 u0x8FFC619C82DECC9B, i64 u0x346EEFF9F705B40F, i64 u0x4E612E2D8FA1A3CD, i64 u0x28B71D50226A638C, i64 u0x9AD62A3B964B2E03, i64 u0x985BA5B3E6A851CE, i64 u0xC9299E8D691F7F8A, i64 u0xEAABEC3B2DE539EB, i64 u0x60973BC8220C4421, i64 u0x0EFEBDB0FF13DB75, i64 u0x0EB100BE568AD67C, i64 u0x551AE412D4DDC4B6, i64 u0x3C55BBD1388450C0, i64 u0x3D6D4A48FEC6026F, i64 u0x57149A7E52C913EC, i64 u0x8DC8726BBAC78B90, i64 u0x290C8374AFD07963, i64 u0xCFB326037A477B97, i64 u0xBD1F991864355105, i64 u0x9D0F103402F51300, i64 u0x0706DFC5B50DB298, i64 u0x49DB261B4A85C97F, i64 u0x0AB7688C773B54CB, i64 u0x1084D04F0154475E, i64 u0x2D089FBDC391FD74, i64 u0x1266C54453A92D7E, i64 u0x60BFDF55D15D0E57, i64 u0x7FE07EAEB2072B97, i64 u0x9A069015EABDC0AD, i64 u0xE62E6DA3968C1336, i64 u0xCB0F8F7E19F431B4, i64 u0xB16CDA19B2C45510, i64 u0xFD40C1F40ABF03C3, i64 u0x32ACBEF63A2681BB, i64 u0x10C4A56B6A054957, i64 u0x991A460AEC468752, i64 u0xC80297AB9B37B077, i64 u0xBF7C0ED18BC19B8A, i64 u0x2AD3E993BBBBC6FB, i64 u0x2188AFD698842792, i64 u0x7B7307AA93BDA90E, i64 u0x594C63011A0C30F1, i64 u0xDD636A03E7A8A2DA, i64 u0x1385D15E4A4206FA, i64 u0xB225BFA2C0A493B9, i64 u0x633C1147824E6B82, i64 u0x216B6B2C34FF3A78, i64 u0x467CA5A078B400E7, i64 u0xDB0338AD9D8E8996, i64 u0xF4C5BFA1F2E5AFF1, i64 u0x9E4F28C715F56A36, i64 u0x4B16F4727A1CBC61, i64 u0x71BFBBA40E440DC3, i64 u0x9A1ABB68D5ECA55F, i64 u0x27A32EDC49D20C1E, i64 u0x9323499C5CE3FEA3, i64 u0x27C3631E01221CF4, i64 u0xF23F6C7F06C19ADB, i64 u0x820953221FDCD326, i64 u0x9D7C270707D70FFC, i64 u0xFD97003D3E7CB9C8, i64 u0xC75A06B9290AEFBD, i64 u0x91348B7A8490E471, i64 u0xDCB3FA97F70366B3, i64 u0x27234E25F8FF1C8E, i64 u0x3E15C745D3EE791F, i64 u0x9BCD60F42726A7E3, i64 u0xB380FD8E3025EB06, i64 u0xADE3ED1A5DADE9EE, i64 u0xC071E6C66DE0F5D9, i64 u0x3D1B8137FAE03600, i64 u0xBC19FD1B7EC1D0E4, i64 u0x168E942BFD516424, i64 u0x6D67029B02D83F94, i64 u0x8EF5B41F42AEB124, i64 u0x6199AFA8F9912992, i64 u0xC811727F841CDF56, i64 u0x3F01014A4AE1153B, i64 u0xF7A71060A105E763, i64 u0x74A3DCD40F1E4EA4, i64 u0x98330328CB403A7F, i64 u0x25E239A0159980DA, i64 u0xB0537DAB45ED32DA, i64 u0x9CB6BF8096884DB8, i64 u0xD54ACF81EFDA5995, i64 u0xB0189D0ADBEFA90C, i64 u0x6D3D965A50BDA947, i64 u0xD6DEA8C8C3CF38D7, i64 u0xF2BBC55BB5006B3C, i64 u0xCF8CC8E644F457F4, i64 u0x4291612868BC0062, i64 u0xE2C363692BE5BC41, i64 u0x19D4220B55ECD105, i64 u0x104CA78F876F66A5, i64 u0xFDC82F28F47D6576, i64 u0xB8CC947616336B34, i64 u0x1D87F77D951FFD9C, i64 u0x691D85FCA1E2F248, i64 u0x1DFD2CDFC776DC69, i64 u0xE4EF720DD0244A9D, i64 u0xDD3D47EDB09DBDDB, i64 u0x2CC2A8618953A28E, i64 u0x450EE760D9C3A6DF, i64 u0x91C5DBC953609433, i64 u0xB63BB4DF282DB218, i64 u0x8240E318608B592F, i64 u0xE79A6679EDCE312F, i64 u0x947B963FE9385D5D, i64 u0xE5E8091AE54D2E65, i64 u0x186BC62B318BDBB1, i64 u0x2595A924E41C7A18, i64 u0x91AB35127DE5545A, i64 u0x82EF3FE0C3A26BF1, i64 u0xC635ED11AFEE9F9A, i64 u0x243B4BB3CBF8F56B, i64 u0x30CDA66270C96542, i64 u0x4786BF216C04F75F, i64 u0xE3EAE05ACE6EE924, i64 u0x88B6AA1578A9DDFE, i64 u0x191FF286C675A78A]
@b32 = global [175 x i32] [i32 u0x00000000, i32 u0x80000000, i32 u0x3F800000, i32 u0xBF800000, i32 u0x3F800001, i32 u0xBF800001, i32 u0x3F7FFFFF, i32 u0xBF7FFFFF, i32 u0x7F800000, i32 u0xFF800000, i32 u0x7FC00000, i32 u0xFFC00000, i32 u0x7FA00000, i32 u0x00000001, i32 u0x80000001, i32 u0x7F7FFFFF, i32 u0xFF7FFFFF, i32 u0x3F000000, i32 u0xBF000000, i32 u0x40200000, i32 u0xC0200000, i32 u0x42B17218, i32 u0xC2B17218, i32 u0x42200000, i32 u0xC2200000, i32 u0xC7B81275, i32 u0xFA102835, i32 u0x55E23C32, i32 u0x019BBA11, i32 u0xF950842F, i32 u0xEBF70BB0, i32 u0x28D52126, i32 u0xA71D176B, i32 u0xC0EBBD0C, i32 u0x61569F79, i32 u0x966D31E2, i32 u0x1210FD6A, i32 u0x89759D75, i32 u0xE259D31C, i32 u0x432AC186, i32 u0xBC309A2E, i32 u0x96001509, i32 u0xD195A8D9, i32 u0x79019DE3, i32 u0x8D14D0AB, i32 u0x2740F5CC, i32 u0x8F804CFE, i32 u0x32481905, i32 u0xDD2F2F51, i32 u0xCF98EEB3, i32 u0x6A76C186, i32 u0xDB9979D1, i32 u0x87AFE4D0, i32 u0x6023B387, i32 u0xA383F984, i32 u0x4A561E92, i32 u0xE1634807, i32 u0xAA5C61ED, i32 u0x4947085C, i32 u0x3E8ABC61, i32 u0x958ADC78, i32 u0x59F08CA3, i32 u0x5F5637AE, i32 u0x238AE351, i32 u0xDF40542B, i32 u0xF3A4758A, i32 u0x53CD90CF, i32 u0xC0A90A69, i32 u0xF8939594, i32 u0x698DEBFC, i32 u0xA3CE5B77, i32 u0x3CFD8242, i32 u0x5E009AC5, i32 u0x3EAEA458, i32 u0xC92B7E7D, i32 u0x3E391EBE, i32 u0xDC6332FD, i32 u0x8BC27C9F, i32 u0xE513AF3A, i32 u0x57A1DD9D, i32 u0x253C3D00, i32 u0x89353C73, i32 u0x68264514, i32 u0x5B11F83D, i32 u0xE040B65C, i32 u0xF6EE1084, i32 u0xE89BD5D3, i32 u0xCBE0752F, i32 u0x3D5D6C1D, i32 u0xDC9C7A39, i32 u0x93384C15, i32 u0x133333A8, i32 u0x2DC1C363, i32 u0x6B3D8AC5, i32 u0x522C656D, i32 u0xC9207987, i32 u0x5A4DC970, i32 u0x768FED85, i32 u0x6C99DD27, i32 u0xF5053866, i32 u0x2C06F03B, i32 u0x3E285928, i32 u0x68BE221C, i32 u0x5D7361E2, i32 u0xA62293E3, i32 u0x162D0693, i32 u0xE93628A4, i32 u0x9D50E168, i32 u0xC6907F88, i32 u0xDD8A70EE, i32 u0x354C8BAD, i32 u0x925A0201, i32 u0x202A3A33, i32 u0x0B897337, i32 u0xBE0F43A5, i32 u0x9B76FA57, i32 u0xACAAC67C, i32 u0x805DEF22, i32 u0x37739238, i32 u0xE3AD0B91, i32 u0x782E1760, i32 u0x29D74248, i32 u0xCDABD8E5, i32 u0xF912B66A, i32 u0xA42828EC, i32 u0x6085816D, i32 u0xD342B894, i32 u0xC9C53EE4, i32 u0x7F812F85, i32 u0xA740C130, i32 u0x7BB8A1DB, i32 u0x3FE417E7, i32 u0x99C2E7DF, i32 u0x9632B812, i32 u0x6402A48C, i32 u0xCB75566D, i32 u0xDE22A029, i32 u0x2467CAA6, i32 u0x88350AC0, i32 u0x08BC5377, i32 u0xA7B7544E, i32 u0x9EE4375D, i32 u0x57FE3CDE, i32 u0x74734EDC, i32 u0xADF4B963, i32 u0x5C0137FA, i32 u0x99FC27E9, i32 u0xC298BD3E, i32 u0xBD1DB6B7, i32 u0xB95CEE6F, i32 u0xAAB25041, i32 u0x8596FBF1, i32 u0xC3374CBC, i32 u0xCDB59D44, i32 u0x5F5CA77A, i32 u0x2283609E, i32 u0x9454E74C, i32 u0x22A0AAF8, i32 u0xC7EA82E0, i32 u0xBA57195C, i32 u0xF06598C2, i32 u0xB1D1E4B6, i32 u0xB42598B9, i32 u0x6780B35C, i32 u0xC491855D, i32 u0x40F9C3F3, i32 u0x05D174EF, i32 u0x92086761, i32 u0x2A1C7186, i32 u0xE5A26B66, i32 u0x956B3FB4, i32 u0xAA968194, i32 u0xDA4F4C74, i32 u0xA1738FFE, i32 u0xCDA2DDEF]
declare i32 @printf(ptr, ...)
@n_acos = private constant [5 x i8] c"acos\00"
declare double @llvm.acos.f64(double)
declare float @llvm.acos.f32(float)
@n_asin = private constant [5 x i8] c"asin\00"
declare double @llvm.asin.f64(double)
declare float @llvm.asin.f32(float)
@n_atan = private constant [5 x i8] c"atan\00"
declare double @llvm.atan.f64(double)
declare float @llvm.atan.f32(float)
@n_sinh = private constant [5 x i8] c"sinh\00"
declare double @llvm.sinh.f64(double)
declare float @llvm.sinh.f32(float)
@n_cosh = private constant [5 x i8] c"cosh\00"
declare double @llvm.cosh.f64(double)
declare float @llvm.cosh.f32(float)
@n_tanh = private constant [5 x i8] c"tanh\00"
declare double @llvm.tanh.f64(double)
declare float @llvm.tanh.f32(float)
@n_exp10 = private constant [6 x i8] c"exp10\00"
declare double @llvm.exp10.f64(double)
declare float @llvm.exp10.f32(float)
@n_sin = private constant [4 x i8] c"sin\00"
declare double @llvm.sin.f64(double)
declare float @llvm.sin.f32(float)
@n_cos = private constant [4 x i8] c"cos\00"
declare double @llvm.cos.f64(double)
declare float @llvm.cos.f32(float)
@n_tan = private constant [4 x i8] c"tan\00"
declare double @llvm.tan.f64(double)
declare float @llvm.tan.f32(float)
@n_exp = private constant [4 x i8] c"exp\00"
declare double @llvm.exp.f64(double)
declare float @llvm.exp.f32(float)
@n_log = private constant [4 x i8] c"log\00"
declare double @llvm.log.f64(double)
declare float @llvm.log.f32(float)
@n_atan2 = private constant [6 x i8] c"atan2\00"
declare double @llvm.atan2.f64(double, double)
declare float @llvm.atan2.f32(float, float)
define i32 @main() {
entry:
  br label %u0
u0:
  br label %l64_acos
l64_acos:
  %i64_acos = phi i64 [0, %u0], [%n64_acos, %l64_acos]
  %p64_acos = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_acos
  %v64_acos = load i64, ptr %p64_acos
  %x64_acos = bitcast i64 %v64_acos to double
  %y64_acos = call double @llvm.acos.f64(double %x64_acos)
  %r64_acos = bitcast double %y64_acos to i64
  %k64_acos = trunc i64 %i64_acos to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_acos, i32 %k64_acos, i64 %r64_acos)
  %n64_acos = add i64 %i64_acos, 1
  %d64_acos = icmp eq i64 %n64_acos, 176
  br i1 %d64_acos, label %m32_acos, label %l64_acos
m32_acos:
  br label %l32_acos
l32_acos:
  %i32_acos = phi i64 [0, %m32_acos], [%n32_acos, %l32_acos]
  %p32_acos = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_acos
  %v32_acos = load i32, ptr %p32_acos
  %x32_acos = bitcast i32 %v32_acos to float
  %y32_acos = call float @llvm.acos.f32(float %x32_acos)
  %r32_acos = bitcast float %y32_acos to i32
  %z32_acos = zext i32 %r32_acos to i64
  %k32_acos = trunc i64 %i32_acos to i32
  %q32_acos = add i32 %k32_acos, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_acos, i32 %q32_acos, i64 %z32_acos)
  %n32_acos = add i64 %i32_acos, 1
  %d32_acos = icmp eq i64 %n32_acos, 175
  br i1 %d32_acos, label %kq_acos, label %l32_acos
kq_acos:
  br label %lk_acos
lk_acos:
  %k_acos = phi i32 [-1200, %kq_acos], [%nk_acos, %lk_acos]
  %xk_acos = sitofp i32 %k_acos to double
  %xq_acos = fdiv double %xk_acos, 997.0
  %yk_acos = call double @llvm.acos.f64(double %xq_acos)
  %rk_acos = bitcast double %yk_acos to i64
  %ki_acos = add i32 %k_acos, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_acos, i32 %ki_acos, i64 %rk_acos)
  %nk_acos = add i32 %k_acos, 8
  %dk_acos = icmp sgt i32 %nk_acos, 1200
  br i1 %dk_acos, label %u1, label %lk_acos
u1:
  br label %l64_asin
l64_asin:
  %i64_asin = phi i64 [0, %u1], [%n64_asin, %l64_asin]
  %p64_asin = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_asin
  %v64_asin = load i64, ptr %p64_asin
  %x64_asin = bitcast i64 %v64_asin to double
  %y64_asin = call double @llvm.asin.f64(double %x64_asin)
  %r64_asin = bitcast double %y64_asin to i64
  %k64_asin = trunc i64 %i64_asin to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_asin, i32 %k64_asin, i64 %r64_asin)
  %n64_asin = add i64 %i64_asin, 1
  %d64_asin = icmp eq i64 %n64_asin, 176
  br i1 %d64_asin, label %m32_asin, label %l64_asin
m32_asin:
  br label %l32_asin
l32_asin:
  %i32_asin = phi i64 [0, %m32_asin], [%n32_asin, %l32_asin]
  %p32_asin = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_asin
  %v32_asin = load i32, ptr %p32_asin
  %x32_asin = bitcast i32 %v32_asin to float
  %y32_asin = call float @llvm.asin.f32(float %x32_asin)
  %r32_asin = bitcast float %y32_asin to i32
  %z32_asin = zext i32 %r32_asin to i64
  %k32_asin = trunc i64 %i32_asin to i32
  %q32_asin = add i32 %k32_asin, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_asin, i32 %q32_asin, i64 %z32_asin)
  %n32_asin = add i64 %i32_asin, 1
  %d32_asin = icmp eq i64 %n32_asin, 175
  br i1 %d32_asin, label %kq_asin, label %l32_asin
kq_asin:
  br label %lk_asin
lk_asin:
  %k_asin = phi i32 [-1200, %kq_asin], [%nk_asin, %lk_asin]
  %xk_asin = sitofp i32 %k_asin to double
  %xq_asin = fdiv double %xk_asin, 997.0
  %yk_asin = call double @llvm.asin.f64(double %xq_asin)
  %rk_asin = bitcast double %yk_asin to i64
  %ki_asin = add i32 %k_asin, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_asin, i32 %ki_asin, i64 %rk_asin)
  %nk_asin = add i32 %k_asin, 8
  %dk_asin = icmp sgt i32 %nk_asin, 1200
  br i1 %dk_asin, label %u2, label %lk_asin
u2:
  br label %l64_atan
l64_atan:
  %i64_atan = phi i64 [0, %u2], [%n64_atan, %l64_atan]
  %p64_atan = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_atan
  %v64_atan = load i64, ptr %p64_atan
  %x64_atan = bitcast i64 %v64_atan to double
  %y64_atan = call double @llvm.atan.f64(double %x64_atan)
  %r64_atan = bitcast double %y64_atan to i64
  %k64_atan = trunc i64 %i64_atan to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan, i32 %k64_atan, i64 %r64_atan)
  %n64_atan = add i64 %i64_atan, 1
  %d64_atan = icmp eq i64 %n64_atan, 176
  br i1 %d64_atan, label %m32_atan, label %l64_atan
m32_atan:
  br label %l32_atan
l32_atan:
  %i32_atan = phi i64 [0, %m32_atan], [%n32_atan, %l32_atan]
  %p32_atan = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_atan
  %v32_atan = load i32, ptr %p32_atan
  %x32_atan = bitcast i32 %v32_atan to float
  %y32_atan = call float @llvm.atan.f32(float %x32_atan)
  %r32_atan = bitcast float %y32_atan to i32
  %z32_atan = zext i32 %r32_atan to i64
  %k32_atan = trunc i64 %i32_atan to i32
  %q32_atan = add i32 %k32_atan, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan, i32 %q32_atan, i64 %z32_atan)
  %n32_atan = add i64 %i32_atan, 1
  %d32_atan = icmp eq i64 %n32_atan, 175
  br i1 %d32_atan, label %kq_atan, label %l32_atan
kq_atan:
  br label %lk_atan
lk_atan:
  %k_atan = phi i32 [-1200, %kq_atan], [%nk_atan, %lk_atan]
  %xk_atan = sitofp i32 %k_atan to double
  %xq_atan = fdiv double %xk_atan, 997.0
  %yk_atan = call double @llvm.atan.f64(double %xq_atan)
  %rk_atan = bitcast double %yk_atan to i64
  %ki_atan = add i32 %k_atan, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan, i32 %ki_atan, i64 %rk_atan)
  %nk_atan = add i32 %k_atan, 8
  %dk_atan = icmp sgt i32 %nk_atan, 1200
  br i1 %dk_atan, label %u3, label %lk_atan
u3:
  br label %l64_sinh
l64_sinh:
  %i64_sinh = phi i64 [0, %u3], [%n64_sinh, %l64_sinh]
  %p64_sinh = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_sinh
  %v64_sinh = load i64, ptr %p64_sinh
  %x64_sinh = bitcast i64 %v64_sinh to double
  %y64_sinh = call double @llvm.sinh.f64(double %x64_sinh)
  %r64_sinh = bitcast double %y64_sinh to i64
  %k64_sinh = trunc i64 %i64_sinh to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sinh, i32 %k64_sinh, i64 %r64_sinh)
  %n64_sinh = add i64 %i64_sinh, 1
  %d64_sinh = icmp eq i64 %n64_sinh, 176
  br i1 %d64_sinh, label %m32_sinh, label %l64_sinh
m32_sinh:
  br label %l32_sinh
l32_sinh:
  %i32_sinh = phi i64 [0, %m32_sinh], [%n32_sinh, %l32_sinh]
  %p32_sinh = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_sinh
  %v32_sinh = load i32, ptr %p32_sinh
  %x32_sinh = bitcast i32 %v32_sinh to float
  %y32_sinh = call float @llvm.sinh.f32(float %x32_sinh)
  %r32_sinh = bitcast float %y32_sinh to i32
  %z32_sinh = zext i32 %r32_sinh to i64
  %k32_sinh = trunc i64 %i32_sinh to i32
  %q32_sinh = add i32 %k32_sinh, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sinh, i32 %q32_sinh, i64 %z32_sinh)
  %n32_sinh = add i64 %i32_sinh, 1
  %d32_sinh = icmp eq i64 %n32_sinh, 175
  br i1 %d32_sinh, label %kq_sinh, label %l32_sinh
kq_sinh:
  br label %lk_sinh
lk_sinh:
  %k_sinh = phi i32 [-1200, %kq_sinh], [%nk_sinh, %lk_sinh]
  %xk_sinh = sitofp i32 %k_sinh to double
  %xq_sinh = fdiv double %xk_sinh, 997.0
  %yk_sinh = call double @llvm.sinh.f64(double %xq_sinh)
  %rk_sinh = bitcast double %yk_sinh to i64
  %ki_sinh = add i32 %k_sinh, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sinh, i32 %ki_sinh, i64 %rk_sinh)
  %nk_sinh = add i32 %k_sinh, 8
  %dk_sinh = icmp sgt i32 %nk_sinh, 1200
  br i1 %dk_sinh, label %u4, label %lk_sinh
u4:
  br label %l64_cosh
l64_cosh:
  %i64_cosh = phi i64 [0, %u4], [%n64_cosh, %l64_cosh]
  %p64_cosh = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_cosh
  %v64_cosh = load i64, ptr %p64_cosh
  %x64_cosh = bitcast i64 %v64_cosh to double
  %y64_cosh = call double @llvm.cosh.f64(double %x64_cosh)
  %r64_cosh = bitcast double %y64_cosh to i64
  %k64_cosh = trunc i64 %i64_cosh to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cosh, i32 %k64_cosh, i64 %r64_cosh)
  %n64_cosh = add i64 %i64_cosh, 1
  %d64_cosh = icmp eq i64 %n64_cosh, 176
  br i1 %d64_cosh, label %m32_cosh, label %l64_cosh
m32_cosh:
  br label %l32_cosh
l32_cosh:
  %i32_cosh = phi i64 [0, %m32_cosh], [%n32_cosh, %l32_cosh]
  %p32_cosh = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_cosh
  %v32_cosh = load i32, ptr %p32_cosh
  %x32_cosh = bitcast i32 %v32_cosh to float
  %y32_cosh = call float @llvm.cosh.f32(float %x32_cosh)
  %r32_cosh = bitcast float %y32_cosh to i32
  %z32_cosh = zext i32 %r32_cosh to i64
  %k32_cosh = trunc i64 %i32_cosh to i32
  %q32_cosh = add i32 %k32_cosh, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cosh, i32 %q32_cosh, i64 %z32_cosh)
  %n32_cosh = add i64 %i32_cosh, 1
  %d32_cosh = icmp eq i64 %n32_cosh, 175
  br i1 %d32_cosh, label %kq_cosh, label %l32_cosh
kq_cosh:
  br label %lk_cosh
lk_cosh:
  %k_cosh = phi i32 [-1200, %kq_cosh], [%nk_cosh, %lk_cosh]
  %xk_cosh = sitofp i32 %k_cosh to double
  %xq_cosh = fdiv double %xk_cosh, 997.0
  %yk_cosh = call double @llvm.cosh.f64(double %xq_cosh)
  %rk_cosh = bitcast double %yk_cosh to i64
  %ki_cosh = add i32 %k_cosh, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cosh, i32 %ki_cosh, i64 %rk_cosh)
  %nk_cosh = add i32 %k_cosh, 8
  %dk_cosh = icmp sgt i32 %nk_cosh, 1200
  br i1 %dk_cosh, label %u5, label %lk_cosh
u5:
  br label %l64_tanh
l64_tanh:
  %i64_tanh = phi i64 [0, %u5], [%n64_tanh, %l64_tanh]
  %p64_tanh = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_tanh
  %v64_tanh = load i64, ptr %p64_tanh
  %x64_tanh = bitcast i64 %v64_tanh to double
  %y64_tanh = call double @llvm.tanh.f64(double %x64_tanh)
  %r64_tanh = bitcast double %y64_tanh to i64
  %k64_tanh = trunc i64 %i64_tanh to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tanh, i32 %k64_tanh, i64 %r64_tanh)
  %n64_tanh = add i64 %i64_tanh, 1
  %d64_tanh = icmp eq i64 %n64_tanh, 176
  br i1 %d64_tanh, label %m32_tanh, label %l64_tanh
m32_tanh:
  br label %l32_tanh
l32_tanh:
  %i32_tanh = phi i64 [0, %m32_tanh], [%n32_tanh, %l32_tanh]
  %p32_tanh = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_tanh
  %v32_tanh = load i32, ptr %p32_tanh
  %x32_tanh = bitcast i32 %v32_tanh to float
  %y32_tanh = call float @llvm.tanh.f32(float %x32_tanh)
  %r32_tanh = bitcast float %y32_tanh to i32
  %z32_tanh = zext i32 %r32_tanh to i64
  %k32_tanh = trunc i64 %i32_tanh to i32
  %q32_tanh = add i32 %k32_tanh, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tanh, i32 %q32_tanh, i64 %z32_tanh)
  %n32_tanh = add i64 %i32_tanh, 1
  %d32_tanh = icmp eq i64 %n32_tanh, 175
  br i1 %d32_tanh, label %kq_tanh, label %l32_tanh
kq_tanh:
  br label %lk_tanh
lk_tanh:
  %k_tanh = phi i32 [-1200, %kq_tanh], [%nk_tanh, %lk_tanh]
  %xk_tanh = sitofp i32 %k_tanh to double
  %xq_tanh = fdiv double %xk_tanh, 997.0
  %yk_tanh = call double @llvm.tanh.f64(double %xq_tanh)
  %rk_tanh = bitcast double %yk_tanh to i64
  %ki_tanh = add i32 %k_tanh, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tanh, i32 %ki_tanh, i64 %rk_tanh)
  %nk_tanh = add i32 %k_tanh, 8
  %dk_tanh = icmp sgt i32 %nk_tanh, 1200
  br i1 %dk_tanh, label %u6, label %lk_tanh
u6:
  br label %l64_exp10
l64_exp10:
  %i64_exp10 = phi i64 [0, %u6], [%n64_exp10, %l64_exp10]
  %p64_exp10 = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_exp10
  %v64_exp10 = load i64, ptr %p64_exp10
  %x64_exp10 = bitcast i64 %v64_exp10 to double
  %y64_exp10 = call double @llvm.exp10.f64(double %x64_exp10)
  %r64_exp10 = bitcast double %y64_exp10 to i64
  %k64_exp10 = trunc i64 %i64_exp10 to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp10, i32 %k64_exp10, i64 %r64_exp10)
  %n64_exp10 = add i64 %i64_exp10, 1
  %d64_exp10 = icmp eq i64 %n64_exp10, 176
  br i1 %d64_exp10, label %m32_exp10, label %l64_exp10
m32_exp10:
  br label %l32_exp10
l32_exp10:
  %i32_exp10 = phi i64 [0, %m32_exp10], [%n32_exp10, %l32_exp10]
  %p32_exp10 = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_exp10
  %v32_exp10 = load i32, ptr %p32_exp10
  %x32_exp10 = bitcast i32 %v32_exp10 to float
  %y32_exp10 = call float @llvm.exp10.f32(float %x32_exp10)
  %r32_exp10 = bitcast float %y32_exp10 to i32
  %z32_exp10 = zext i32 %r32_exp10 to i64
  %k32_exp10 = trunc i64 %i32_exp10 to i32
  %q32_exp10 = add i32 %k32_exp10, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp10, i32 %q32_exp10, i64 %z32_exp10)
  %n32_exp10 = add i64 %i32_exp10, 1
  %d32_exp10 = icmp eq i64 %n32_exp10, 175
  br i1 %d32_exp10, label %kq_exp10, label %l32_exp10
kq_exp10:
  br label %lk_exp10
lk_exp10:
  %k_exp10 = phi i32 [-1200, %kq_exp10], [%nk_exp10, %lk_exp10]
  %xk_exp10 = sitofp i32 %k_exp10 to double
  %xq_exp10 = fdiv double %xk_exp10, 997.0
  %yk_exp10 = call double @llvm.exp10.f64(double %xq_exp10)
  %rk_exp10 = bitcast double %yk_exp10 to i64
  %ki_exp10 = add i32 %k_exp10, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp10, i32 %ki_exp10, i64 %rk_exp10)
  %nk_exp10 = add i32 %k_exp10, 8
  %dk_exp10 = icmp sgt i32 %nk_exp10, 1200
  br i1 %dk_exp10, label %u7, label %lk_exp10
u7:
  br label %l64_sin
l64_sin:
  %i64_sin = phi i64 [0, %u7], [%n64_sin, %l64_sin]
  %p64_sin = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_sin
  %v64_sin = load i64, ptr %p64_sin
  %x64_sin = bitcast i64 %v64_sin to double
  %y64_sin = call double @llvm.sin.f64(double %x64_sin)
  %r64_sin = bitcast double %y64_sin to i64
  %k64_sin = trunc i64 %i64_sin to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sin, i32 %k64_sin, i64 %r64_sin)
  %n64_sin = add i64 %i64_sin, 1
  %d64_sin = icmp eq i64 %n64_sin, 176
  br i1 %d64_sin, label %m32_sin, label %l64_sin
m32_sin:
  br label %l32_sin
l32_sin:
  %i32_sin = phi i64 [0, %m32_sin], [%n32_sin, %l32_sin]
  %p32_sin = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_sin
  %v32_sin = load i32, ptr %p32_sin
  %x32_sin = bitcast i32 %v32_sin to float
  %y32_sin = call float @llvm.sin.f32(float %x32_sin)
  %r32_sin = bitcast float %y32_sin to i32
  %z32_sin = zext i32 %r32_sin to i64
  %k32_sin = trunc i64 %i32_sin to i32
  %q32_sin = add i32 %k32_sin, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sin, i32 %q32_sin, i64 %z32_sin)
  %n32_sin = add i64 %i32_sin, 1
  %d32_sin = icmp eq i64 %n32_sin, 175
  br i1 %d32_sin, label %kq_sin, label %l32_sin
kq_sin:
  br label %lk_sin
lk_sin:
  %k_sin = phi i32 [-1200, %kq_sin], [%nk_sin, %lk_sin]
  %xk_sin = sitofp i32 %k_sin to double
  %xq_sin = fdiv double %xk_sin, 997.0
  %yk_sin = call double @llvm.sin.f64(double %xq_sin)
  %rk_sin = bitcast double %yk_sin to i64
  %ki_sin = add i32 %k_sin, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_sin, i32 %ki_sin, i64 %rk_sin)
  %nk_sin = add i32 %k_sin, 8
  %dk_sin = icmp sgt i32 %nk_sin, 1200
  br i1 %dk_sin, label %u8, label %lk_sin
u8:
  br label %l64_cos
l64_cos:
  %i64_cos = phi i64 [0, %u8], [%n64_cos, %l64_cos]
  %p64_cos = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_cos
  %v64_cos = load i64, ptr %p64_cos
  %x64_cos = bitcast i64 %v64_cos to double
  %y64_cos = call double @llvm.cos.f64(double %x64_cos)
  %r64_cos = bitcast double %y64_cos to i64
  %k64_cos = trunc i64 %i64_cos to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cos, i32 %k64_cos, i64 %r64_cos)
  %n64_cos = add i64 %i64_cos, 1
  %d64_cos = icmp eq i64 %n64_cos, 176
  br i1 %d64_cos, label %m32_cos, label %l64_cos
m32_cos:
  br label %l32_cos
l32_cos:
  %i32_cos = phi i64 [0, %m32_cos], [%n32_cos, %l32_cos]
  %p32_cos = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_cos
  %v32_cos = load i32, ptr %p32_cos
  %x32_cos = bitcast i32 %v32_cos to float
  %y32_cos = call float @llvm.cos.f32(float %x32_cos)
  %r32_cos = bitcast float %y32_cos to i32
  %z32_cos = zext i32 %r32_cos to i64
  %k32_cos = trunc i64 %i32_cos to i32
  %q32_cos = add i32 %k32_cos, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cos, i32 %q32_cos, i64 %z32_cos)
  %n32_cos = add i64 %i32_cos, 1
  %d32_cos = icmp eq i64 %n32_cos, 175
  br i1 %d32_cos, label %kq_cos, label %l32_cos
kq_cos:
  br label %lk_cos
lk_cos:
  %k_cos = phi i32 [-1200, %kq_cos], [%nk_cos, %lk_cos]
  %xk_cos = sitofp i32 %k_cos to double
  %xq_cos = fdiv double %xk_cos, 997.0
  %yk_cos = call double @llvm.cos.f64(double %xq_cos)
  %rk_cos = bitcast double %yk_cos to i64
  %ki_cos = add i32 %k_cos, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_cos, i32 %ki_cos, i64 %rk_cos)
  %nk_cos = add i32 %k_cos, 8
  %dk_cos = icmp sgt i32 %nk_cos, 1200
  br i1 %dk_cos, label %u9, label %lk_cos
u9:
  br label %l64_tan
l64_tan:
  %i64_tan = phi i64 [0, %u9], [%n64_tan, %l64_tan]
  %p64_tan = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_tan
  %v64_tan = load i64, ptr %p64_tan
  %x64_tan = bitcast i64 %v64_tan to double
  %y64_tan = call double @llvm.tan.f64(double %x64_tan)
  %r64_tan = bitcast double %y64_tan to i64
  %k64_tan = trunc i64 %i64_tan to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tan, i32 %k64_tan, i64 %r64_tan)
  %n64_tan = add i64 %i64_tan, 1
  %d64_tan = icmp eq i64 %n64_tan, 176
  br i1 %d64_tan, label %m32_tan, label %l64_tan
m32_tan:
  br label %l32_tan
l32_tan:
  %i32_tan = phi i64 [0, %m32_tan], [%n32_tan, %l32_tan]
  %p32_tan = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_tan
  %v32_tan = load i32, ptr %p32_tan
  %x32_tan = bitcast i32 %v32_tan to float
  %y32_tan = call float @llvm.tan.f32(float %x32_tan)
  %r32_tan = bitcast float %y32_tan to i32
  %z32_tan = zext i32 %r32_tan to i64
  %k32_tan = trunc i64 %i32_tan to i32
  %q32_tan = add i32 %k32_tan, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tan, i32 %q32_tan, i64 %z32_tan)
  %n32_tan = add i64 %i32_tan, 1
  %d32_tan = icmp eq i64 %n32_tan, 175
  br i1 %d32_tan, label %kq_tan, label %l32_tan
kq_tan:
  br label %lk_tan
lk_tan:
  %k_tan = phi i32 [-1200, %kq_tan], [%nk_tan, %lk_tan]
  %xk_tan = sitofp i32 %k_tan to double
  %xq_tan = fdiv double %xk_tan, 997.0
  %yk_tan = call double @llvm.tan.f64(double %xq_tan)
  %rk_tan = bitcast double %yk_tan to i64
  %ki_tan = add i32 %k_tan, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_tan, i32 %ki_tan, i64 %rk_tan)
  %nk_tan = add i32 %k_tan, 8
  %dk_tan = icmp sgt i32 %nk_tan, 1200
  br i1 %dk_tan, label %u10, label %lk_tan
u10:
  br label %l64_exp
l64_exp:
  %i64_exp = phi i64 [0, %u10], [%n64_exp, %l64_exp]
  %p64_exp = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_exp
  %v64_exp = load i64, ptr %p64_exp
  %x64_exp = bitcast i64 %v64_exp to double
  %y64_exp = call double @llvm.exp.f64(double %x64_exp)
  %r64_exp = bitcast double %y64_exp to i64
  %k64_exp = trunc i64 %i64_exp to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp, i32 %k64_exp, i64 %r64_exp)
  %n64_exp = add i64 %i64_exp, 1
  %d64_exp = icmp eq i64 %n64_exp, 176
  br i1 %d64_exp, label %m32_exp, label %l64_exp
m32_exp:
  br label %l32_exp
l32_exp:
  %i32_exp = phi i64 [0, %m32_exp], [%n32_exp, %l32_exp]
  %p32_exp = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_exp
  %v32_exp = load i32, ptr %p32_exp
  %x32_exp = bitcast i32 %v32_exp to float
  %y32_exp = call float @llvm.exp.f32(float %x32_exp)
  %r32_exp = bitcast float %y32_exp to i32
  %z32_exp = zext i32 %r32_exp to i64
  %k32_exp = trunc i64 %i32_exp to i32
  %q32_exp = add i32 %k32_exp, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp, i32 %q32_exp, i64 %z32_exp)
  %n32_exp = add i64 %i32_exp, 1
  %d32_exp = icmp eq i64 %n32_exp, 175
  br i1 %d32_exp, label %kq_exp, label %l32_exp
kq_exp:
  br label %lk_exp
lk_exp:
  %k_exp = phi i32 [-1200, %kq_exp], [%nk_exp, %lk_exp]
  %xk_exp = sitofp i32 %k_exp to double
  %xq_exp = fdiv double %xk_exp, 997.0
  %yk_exp = call double @llvm.exp.f64(double %xq_exp)
  %rk_exp = bitcast double %yk_exp to i64
  %ki_exp = add i32 %k_exp, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_exp, i32 %ki_exp, i64 %rk_exp)
  %nk_exp = add i32 %k_exp, 8
  %dk_exp = icmp sgt i32 %nk_exp, 1200
  br i1 %dk_exp, label %u11, label %lk_exp
u11:
  br label %l64_log
l64_log:
  %i64_log = phi i64 [0, %u11], [%n64_log, %l64_log]
  %p64_log = getelementptr [176 x i64], ptr @b64, i64 0, i64 %i64_log
  %v64_log = load i64, ptr %p64_log
  %x64_log = bitcast i64 %v64_log to double
  %y64_log = call double @llvm.log.f64(double %x64_log)
  %r64_log = bitcast double %y64_log to i64
  %k64_log = trunc i64 %i64_log to i32
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_log, i32 %k64_log, i64 %r64_log)
  %n64_log = add i64 %i64_log, 1
  %d64_log = icmp eq i64 %n64_log, 176
  br i1 %d64_log, label %m32_log, label %l64_log
m32_log:
  br label %l32_log
l32_log:
  %i32_log = phi i64 [0, %m32_log], [%n32_log, %l32_log]
  %p32_log = getelementptr [175 x i32], ptr @b32, i64 0, i64 %i32_log
  %v32_log = load i32, ptr %p32_log
  %x32_log = bitcast i32 %v32_log to float
  %y32_log = call float @llvm.log.f32(float %x32_log)
  %r32_log = bitcast float %y32_log to i32
  %z32_log = zext i32 %r32_log to i64
  %k32_log = trunc i64 %i32_log to i32
  %q32_log = add i32 %k32_log, 1000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_log, i32 %q32_log, i64 %z32_log)
  %n32_log = add i64 %i32_log, 1
  %d32_log = icmp eq i64 %n32_log, 175
  br i1 %d32_log, label %kq_log, label %l32_log
kq_log:
  br label %lk_log
lk_log:
  %k_log = phi i32 [-1200, %kq_log], [%nk_log, %lk_log]
  %xk_log = sitofp i32 %k_log to double
  %xq_log = fdiv double %xk_log, 997.0
  %yk_log = call double @llvm.log.f64(double %xq_log)
  %rk_log = bitcast double %yk_log to i64
  %ki_log = add i32 %k_log, 5000
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_log, i32 %ki_log, i64 %rk_log)
  %nk_log = add i32 %k_log, 8
  %dk_log = icmp sgt i32 %nk_log, 1200
  br i1 %dk_log, label %u12, label %lk_log
u12:
  %ay_1_1 = bitcast i64 u0x0000000000000000 to double
  %ax_1_1 = bitcast i64 u0x0000000000000000 to double
  %ar_1_1 = call double @llvm.atan2.f64(double %ay_1_1, double %ax_1_1)
  %ab_1_1 = bitcast double %ar_1_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 11, i64 %ab_1_1)
  %fy_1_1 = bitcast i32 u0x00000000 to float
  %fx_1_1 = bitcast i32 u0x00000000 to float
  %fr_1_1 = call float @llvm.atan2.f32(float %fy_1_1, float %fx_1_1)
  %fb_1_1 = bitcast float %fr_1_1 to i32
  %fz_1_1 = zext i32 %fb_1_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1011, i64 %fz_1_1)
  %ay_1_2 = bitcast i64 u0x0000000000000000 to double
  %ax_1_2 = bitcast i64 u0x8000000000000000 to double
  %ar_1_2 = call double @llvm.atan2.f64(double %ay_1_2, double %ax_1_2)
  %ab_1_2 = bitcast double %ar_1_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 12, i64 %ab_1_2)
  %fy_1_2 = bitcast i32 u0x00000000 to float
  %fx_1_2 = bitcast i32 u0x80000000 to float
  %fr_1_2 = call float @llvm.atan2.f32(float %fy_1_2, float %fx_1_2)
  %fb_1_2 = bitcast float %fr_1_2 to i32
  %fz_1_2 = zext i32 %fb_1_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1012, i64 %fz_1_2)
  %ay_1_3 = bitcast i64 u0x0000000000000000 to double
  %ax_1_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_1_3 = call double @llvm.atan2.f64(double %ay_1_3, double %ax_1_3)
  %ab_1_3 = bitcast double %ar_1_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 13, i64 %ab_1_3)
  %fy_1_3 = bitcast i32 u0x00000000 to float
  %fx_1_3 = bitcast i32 u0x3F800000 to float
  %fr_1_3 = call float @llvm.atan2.f32(float %fy_1_3, float %fx_1_3)
  %fb_1_3 = bitcast float %fr_1_3 to i32
  %fz_1_3 = zext i32 %fb_1_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1013, i64 %fz_1_3)
  %ay_1_4 = bitcast i64 u0x0000000000000000 to double
  %ax_1_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_1_4 = call double @llvm.atan2.f64(double %ay_1_4, double %ax_1_4)
  %ab_1_4 = bitcast double %ar_1_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 14, i64 %ab_1_4)
  %fy_1_4 = bitcast i32 u0x00000000 to float
  %fx_1_4 = bitcast i32 u0xBF800000 to float
  %fr_1_4 = call float @llvm.atan2.f32(float %fy_1_4, float %fx_1_4)
  %fb_1_4 = bitcast float %fr_1_4 to i32
  %fz_1_4 = zext i32 %fb_1_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1014, i64 %fz_1_4)
  %ay_1_5 = bitcast i64 u0x0000000000000000 to double
  %ax_1_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_1_5 = call double @llvm.atan2.f64(double %ay_1_5, double %ax_1_5)
  %ab_1_5 = bitcast double %ar_1_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 15, i64 %ab_1_5)
  %fy_1_5 = bitcast i32 u0x00000000 to float
  %fx_1_5 = bitcast i32 u0x7F800000 to float
  %fr_1_5 = call float @llvm.atan2.f32(float %fy_1_5, float %fx_1_5)
  %fb_1_5 = bitcast float %fr_1_5 to i32
  %fz_1_5 = zext i32 %fb_1_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1015, i64 %fz_1_5)
  %ay_1_6 = bitcast i64 u0x0000000000000000 to double
  %ax_1_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_1_6 = call double @llvm.atan2.f64(double %ay_1_6, double %ax_1_6)
  %ab_1_6 = bitcast double %ar_1_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 16, i64 %ab_1_6)
  %fy_1_6 = bitcast i32 u0x00000000 to float
  %fx_1_6 = bitcast i32 u0xFF800000 to float
  %fr_1_6 = call float @llvm.atan2.f32(float %fy_1_6, float %fx_1_6)
  %fb_1_6 = bitcast float %fr_1_6 to i32
  %fz_1_6 = zext i32 %fb_1_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1016, i64 %fz_1_6)
  %ay_1_7 = bitcast i64 u0x0000000000000000 to double
  %ax_1_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_1_7 = call double @llvm.atan2.f64(double %ay_1_7, double %ax_1_7)
  %ab_1_7 = bitcast double %ar_1_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 17, i64 %ab_1_7)
  %fy_1_7 = bitcast i32 u0x00000000 to float
  %fx_1_7 = bitcast i32 u0x7FC00000 to float
  %fr_1_7 = call float @llvm.atan2.f32(float %fy_1_7, float %fx_1_7)
  %fb_1_7 = bitcast float %fr_1_7 to i32
  %fz_1_7 = zext i32 %fb_1_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1017, i64 %fz_1_7)
  %ay_1_8 = bitcast i64 u0x0000000000000000 to double
  %ax_1_8 = bitcast i64 u0x4004000000000000 to double
  %ar_1_8 = call double @llvm.atan2.f64(double %ay_1_8, double %ax_1_8)
  %ab_1_8 = bitcast double %ar_1_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 18, i64 %ab_1_8)
  %fy_1_8 = bitcast i32 u0x00000000 to float
  %fx_1_8 = bitcast i32 u0x40200000 to float
  %fr_1_8 = call float @llvm.atan2.f32(float %fy_1_8, float %fx_1_8)
  %fb_1_8 = bitcast float %fr_1_8 to i32
  %fz_1_8 = zext i32 %fb_1_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1018, i64 %fz_1_8)
  %ay_1_9 = bitcast i64 u0x0000000000000000 to double
  %ax_1_9 = bitcast i64 u0xC004000000000000 to double
  %ar_1_9 = call double @llvm.atan2.f64(double %ay_1_9, double %ax_1_9)
  %ab_1_9 = bitcast double %ar_1_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 19, i64 %ab_1_9)
  %fy_1_9 = bitcast i32 u0x00000000 to float
  %fx_1_9 = bitcast i32 u0xC0200000 to float
  %fr_1_9 = call float @llvm.atan2.f32(float %fy_1_9, float %fx_1_9)
  %fb_1_9 = bitcast float %fr_1_9 to i32
  %fz_1_9 = zext i32 %fb_1_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1019, i64 %fz_1_9)
  %ay_2_1 = bitcast i64 u0x8000000000000000 to double
  %ax_2_1 = bitcast i64 u0x0000000000000000 to double
  %ar_2_1 = call double @llvm.atan2.f64(double %ay_2_1, double %ax_2_1)
  %ab_2_1 = bitcast double %ar_2_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 21, i64 %ab_2_1)
  %fy_2_1 = bitcast i32 u0x80000000 to float
  %fx_2_1 = bitcast i32 u0x00000000 to float
  %fr_2_1 = call float @llvm.atan2.f32(float %fy_2_1, float %fx_2_1)
  %fb_2_1 = bitcast float %fr_2_1 to i32
  %fz_2_1 = zext i32 %fb_2_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1021, i64 %fz_2_1)
  %ay_2_2 = bitcast i64 u0x8000000000000000 to double
  %ax_2_2 = bitcast i64 u0x8000000000000000 to double
  %ar_2_2 = call double @llvm.atan2.f64(double %ay_2_2, double %ax_2_2)
  %ab_2_2 = bitcast double %ar_2_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 22, i64 %ab_2_2)
  %fy_2_2 = bitcast i32 u0x80000000 to float
  %fx_2_2 = bitcast i32 u0x80000000 to float
  %fr_2_2 = call float @llvm.atan2.f32(float %fy_2_2, float %fx_2_2)
  %fb_2_2 = bitcast float %fr_2_2 to i32
  %fz_2_2 = zext i32 %fb_2_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1022, i64 %fz_2_2)
  %ay_2_3 = bitcast i64 u0x8000000000000000 to double
  %ax_2_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_2_3 = call double @llvm.atan2.f64(double %ay_2_3, double %ax_2_3)
  %ab_2_3 = bitcast double %ar_2_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 23, i64 %ab_2_3)
  %fy_2_3 = bitcast i32 u0x80000000 to float
  %fx_2_3 = bitcast i32 u0x3F800000 to float
  %fr_2_3 = call float @llvm.atan2.f32(float %fy_2_3, float %fx_2_3)
  %fb_2_3 = bitcast float %fr_2_3 to i32
  %fz_2_3 = zext i32 %fb_2_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1023, i64 %fz_2_3)
  %ay_2_4 = bitcast i64 u0x8000000000000000 to double
  %ax_2_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_2_4 = call double @llvm.atan2.f64(double %ay_2_4, double %ax_2_4)
  %ab_2_4 = bitcast double %ar_2_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 24, i64 %ab_2_4)
  %fy_2_4 = bitcast i32 u0x80000000 to float
  %fx_2_4 = bitcast i32 u0xBF800000 to float
  %fr_2_4 = call float @llvm.atan2.f32(float %fy_2_4, float %fx_2_4)
  %fb_2_4 = bitcast float %fr_2_4 to i32
  %fz_2_4 = zext i32 %fb_2_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1024, i64 %fz_2_4)
  %ay_2_5 = bitcast i64 u0x8000000000000000 to double
  %ax_2_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_2_5 = call double @llvm.atan2.f64(double %ay_2_5, double %ax_2_5)
  %ab_2_5 = bitcast double %ar_2_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 25, i64 %ab_2_5)
  %fy_2_5 = bitcast i32 u0x80000000 to float
  %fx_2_5 = bitcast i32 u0x7F800000 to float
  %fr_2_5 = call float @llvm.atan2.f32(float %fy_2_5, float %fx_2_5)
  %fb_2_5 = bitcast float %fr_2_5 to i32
  %fz_2_5 = zext i32 %fb_2_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1025, i64 %fz_2_5)
  %ay_2_6 = bitcast i64 u0x8000000000000000 to double
  %ax_2_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_2_6 = call double @llvm.atan2.f64(double %ay_2_6, double %ax_2_6)
  %ab_2_6 = bitcast double %ar_2_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 26, i64 %ab_2_6)
  %fy_2_6 = bitcast i32 u0x80000000 to float
  %fx_2_6 = bitcast i32 u0xFF800000 to float
  %fr_2_6 = call float @llvm.atan2.f32(float %fy_2_6, float %fx_2_6)
  %fb_2_6 = bitcast float %fr_2_6 to i32
  %fz_2_6 = zext i32 %fb_2_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1026, i64 %fz_2_6)
  %ay_2_7 = bitcast i64 u0x8000000000000000 to double
  %ax_2_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_2_7 = call double @llvm.atan2.f64(double %ay_2_7, double %ax_2_7)
  %ab_2_7 = bitcast double %ar_2_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 27, i64 %ab_2_7)
  %fy_2_7 = bitcast i32 u0x80000000 to float
  %fx_2_7 = bitcast i32 u0x7FC00000 to float
  %fr_2_7 = call float @llvm.atan2.f32(float %fy_2_7, float %fx_2_7)
  %fb_2_7 = bitcast float %fr_2_7 to i32
  %fz_2_7 = zext i32 %fb_2_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1027, i64 %fz_2_7)
  %ay_2_8 = bitcast i64 u0x8000000000000000 to double
  %ax_2_8 = bitcast i64 u0x4004000000000000 to double
  %ar_2_8 = call double @llvm.atan2.f64(double %ay_2_8, double %ax_2_8)
  %ab_2_8 = bitcast double %ar_2_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 28, i64 %ab_2_8)
  %fy_2_8 = bitcast i32 u0x80000000 to float
  %fx_2_8 = bitcast i32 u0x40200000 to float
  %fr_2_8 = call float @llvm.atan2.f32(float %fy_2_8, float %fx_2_8)
  %fb_2_8 = bitcast float %fr_2_8 to i32
  %fz_2_8 = zext i32 %fb_2_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1028, i64 %fz_2_8)
  %ay_2_9 = bitcast i64 u0x8000000000000000 to double
  %ax_2_9 = bitcast i64 u0xC004000000000000 to double
  %ar_2_9 = call double @llvm.atan2.f64(double %ay_2_9, double %ax_2_9)
  %ab_2_9 = bitcast double %ar_2_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 29, i64 %ab_2_9)
  %fy_2_9 = bitcast i32 u0x80000000 to float
  %fx_2_9 = bitcast i32 u0xC0200000 to float
  %fr_2_9 = call float @llvm.atan2.f32(float %fy_2_9, float %fx_2_9)
  %fb_2_9 = bitcast float %fr_2_9 to i32
  %fz_2_9 = zext i32 %fb_2_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1029, i64 %fz_2_9)
  %ay_3_1 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_1 = bitcast i64 u0x0000000000000000 to double
  %ar_3_1 = call double @llvm.atan2.f64(double %ay_3_1, double %ax_3_1)
  %ab_3_1 = bitcast double %ar_3_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 31, i64 %ab_3_1)
  %fy_3_1 = bitcast i32 u0x3F800000 to float
  %fx_3_1 = bitcast i32 u0x00000000 to float
  %fr_3_1 = call float @llvm.atan2.f32(float %fy_3_1, float %fx_3_1)
  %fb_3_1 = bitcast float %fr_3_1 to i32
  %fz_3_1 = zext i32 %fb_3_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1031, i64 %fz_3_1)
  %ay_3_2 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_2 = bitcast i64 u0x8000000000000000 to double
  %ar_3_2 = call double @llvm.atan2.f64(double %ay_3_2, double %ax_3_2)
  %ab_3_2 = bitcast double %ar_3_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 32, i64 %ab_3_2)
  %fy_3_2 = bitcast i32 u0x3F800000 to float
  %fx_3_2 = bitcast i32 u0x80000000 to float
  %fr_3_2 = call float @llvm.atan2.f32(float %fy_3_2, float %fx_3_2)
  %fb_3_2 = bitcast float %fr_3_2 to i32
  %fz_3_2 = zext i32 %fb_3_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1032, i64 %fz_3_2)
  %ay_3_3 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_3_3 = call double @llvm.atan2.f64(double %ay_3_3, double %ax_3_3)
  %ab_3_3 = bitcast double %ar_3_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 33, i64 %ab_3_3)
  %fy_3_3 = bitcast i32 u0x3F800000 to float
  %fx_3_3 = bitcast i32 u0x3F800000 to float
  %fr_3_3 = call float @llvm.atan2.f32(float %fy_3_3, float %fx_3_3)
  %fb_3_3 = bitcast float %fr_3_3 to i32
  %fz_3_3 = zext i32 %fb_3_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1033, i64 %fz_3_3)
  %ay_3_4 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_3_4 = call double @llvm.atan2.f64(double %ay_3_4, double %ax_3_4)
  %ab_3_4 = bitcast double %ar_3_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 34, i64 %ab_3_4)
  %fy_3_4 = bitcast i32 u0x3F800000 to float
  %fx_3_4 = bitcast i32 u0xBF800000 to float
  %fr_3_4 = call float @llvm.atan2.f32(float %fy_3_4, float %fx_3_4)
  %fb_3_4 = bitcast float %fr_3_4 to i32
  %fz_3_4 = zext i32 %fb_3_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1034, i64 %fz_3_4)
  %ay_3_5 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_3_5 = call double @llvm.atan2.f64(double %ay_3_5, double %ax_3_5)
  %ab_3_5 = bitcast double %ar_3_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 35, i64 %ab_3_5)
  %fy_3_5 = bitcast i32 u0x3F800000 to float
  %fx_3_5 = bitcast i32 u0x7F800000 to float
  %fr_3_5 = call float @llvm.atan2.f32(float %fy_3_5, float %fx_3_5)
  %fb_3_5 = bitcast float %fr_3_5 to i32
  %fz_3_5 = zext i32 %fb_3_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1035, i64 %fz_3_5)
  %ay_3_6 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_3_6 = call double @llvm.atan2.f64(double %ay_3_6, double %ax_3_6)
  %ab_3_6 = bitcast double %ar_3_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 36, i64 %ab_3_6)
  %fy_3_6 = bitcast i32 u0x3F800000 to float
  %fx_3_6 = bitcast i32 u0xFF800000 to float
  %fr_3_6 = call float @llvm.atan2.f32(float %fy_3_6, float %fx_3_6)
  %fb_3_6 = bitcast float %fr_3_6 to i32
  %fz_3_6 = zext i32 %fb_3_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1036, i64 %fz_3_6)
  %ay_3_7 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_3_7 = call double @llvm.atan2.f64(double %ay_3_7, double %ax_3_7)
  %ab_3_7 = bitcast double %ar_3_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 37, i64 %ab_3_7)
  %fy_3_7 = bitcast i32 u0x3F800000 to float
  %fx_3_7 = bitcast i32 u0x7FC00000 to float
  %fr_3_7 = call float @llvm.atan2.f32(float %fy_3_7, float %fx_3_7)
  %fb_3_7 = bitcast float %fr_3_7 to i32
  %fz_3_7 = zext i32 %fb_3_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1037, i64 %fz_3_7)
  %ay_3_8 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_8 = bitcast i64 u0x4004000000000000 to double
  %ar_3_8 = call double @llvm.atan2.f64(double %ay_3_8, double %ax_3_8)
  %ab_3_8 = bitcast double %ar_3_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 38, i64 %ab_3_8)
  %fy_3_8 = bitcast i32 u0x3F800000 to float
  %fx_3_8 = bitcast i32 u0x40200000 to float
  %fr_3_8 = call float @llvm.atan2.f32(float %fy_3_8, float %fx_3_8)
  %fb_3_8 = bitcast float %fr_3_8 to i32
  %fz_3_8 = zext i32 %fb_3_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1038, i64 %fz_3_8)
  %ay_3_9 = bitcast i64 u0x3FF0000000000000 to double
  %ax_3_9 = bitcast i64 u0xC004000000000000 to double
  %ar_3_9 = call double @llvm.atan2.f64(double %ay_3_9, double %ax_3_9)
  %ab_3_9 = bitcast double %ar_3_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 39, i64 %ab_3_9)
  %fy_3_9 = bitcast i32 u0x3F800000 to float
  %fx_3_9 = bitcast i32 u0xC0200000 to float
  %fr_3_9 = call float @llvm.atan2.f32(float %fy_3_9, float %fx_3_9)
  %fb_3_9 = bitcast float %fr_3_9 to i32
  %fz_3_9 = zext i32 %fb_3_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1039, i64 %fz_3_9)
  %ay_4_1 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_1 = bitcast i64 u0x0000000000000000 to double
  %ar_4_1 = call double @llvm.atan2.f64(double %ay_4_1, double %ax_4_1)
  %ab_4_1 = bitcast double %ar_4_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 41, i64 %ab_4_1)
  %fy_4_1 = bitcast i32 u0xBF800000 to float
  %fx_4_1 = bitcast i32 u0x00000000 to float
  %fr_4_1 = call float @llvm.atan2.f32(float %fy_4_1, float %fx_4_1)
  %fb_4_1 = bitcast float %fr_4_1 to i32
  %fz_4_1 = zext i32 %fb_4_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1041, i64 %fz_4_1)
  %ay_4_2 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_2 = bitcast i64 u0x8000000000000000 to double
  %ar_4_2 = call double @llvm.atan2.f64(double %ay_4_2, double %ax_4_2)
  %ab_4_2 = bitcast double %ar_4_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 42, i64 %ab_4_2)
  %fy_4_2 = bitcast i32 u0xBF800000 to float
  %fx_4_2 = bitcast i32 u0x80000000 to float
  %fr_4_2 = call float @llvm.atan2.f32(float %fy_4_2, float %fx_4_2)
  %fb_4_2 = bitcast float %fr_4_2 to i32
  %fz_4_2 = zext i32 %fb_4_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1042, i64 %fz_4_2)
  %ay_4_3 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_4_3 = call double @llvm.atan2.f64(double %ay_4_3, double %ax_4_3)
  %ab_4_3 = bitcast double %ar_4_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 43, i64 %ab_4_3)
  %fy_4_3 = bitcast i32 u0xBF800000 to float
  %fx_4_3 = bitcast i32 u0x3F800000 to float
  %fr_4_3 = call float @llvm.atan2.f32(float %fy_4_3, float %fx_4_3)
  %fb_4_3 = bitcast float %fr_4_3 to i32
  %fz_4_3 = zext i32 %fb_4_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1043, i64 %fz_4_3)
  %ay_4_4 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_4_4 = call double @llvm.atan2.f64(double %ay_4_4, double %ax_4_4)
  %ab_4_4 = bitcast double %ar_4_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 44, i64 %ab_4_4)
  %fy_4_4 = bitcast i32 u0xBF800000 to float
  %fx_4_4 = bitcast i32 u0xBF800000 to float
  %fr_4_4 = call float @llvm.atan2.f32(float %fy_4_4, float %fx_4_4)
  %fb_4_4 = bitcast float %fr_4_4 to i32
  %fz_4_4 = zext i32 %fb_4_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1044, i64 %fz_4_4)
  %ay_4_5 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_4_5 = call double @llvm.atan2.f64(double %ay_4_5, double %ax_4_5)
  %ab_4_5 = bitcast double %ar_4_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 45, i64 %ab_4_5)
  %fy_4_5 = bitcast i32 u0xBF800000 to float
  %fx_4_5 = bitcast i32 u0x7F800000 to float
  %fr_4_5 = call float @llvm.atan2.f32(float %fy_4_5, float %fx_4_5)
  %fb_4_5 = bitcast float %fr_4_5 to i32
  %fz_4_5 = zext i32 %fb_4_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1045, i64 %fz_4_5)
  %ay_4_6 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_4_6 = call double @llvm.atan2.f64(double %ay_4_6, double %ax_4_6)
  %ab_4_6 = bitcast double %ar_4_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 46, i64 %ab_4_6)
  %fy_4_6 = bitcast i32 u0xBF800000 to float
  %fx_4_6 = bitcast i32 u0xFF800000 to float
  %fr_4_6 = call float @llvm.atan2.f32(float %fy_4_6, float %fx_4_6)
  %fb_4_6 = bitcast float %fr_4_6 to i32
  %fz_4_6 = zext i32 %fb_4_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1046, i64 %fz_4_6)
  %ay_4_7 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_4_7 = call double @llvm.atan2.f64(double %ay_4_7, double %ax_4_7)
  %ab_4_7 = bitcast double %ar_4_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 47, i64 %ab_4_7)
  %fy_4_7 = bitcast i32 u0xBF800000 to float
  %fx_4_7 = bitcast i32 u0x7FC00000 to float
  %fr_4_7 = call float @llvm.atan2.f32(float %fy_4_7, float %fx_4_7)
  %fb_4_7 = bitcast float %fr_4_7 to i32
  %fz_4_7 = zext i32 %fb_4_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1047, i64 %fz_4_7)
  %ay_4_8 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_8 = bitcast i64 u0x4004000000000000 to double
  %ar_4_8 = call double @llvm.atan2.f64(double %ay_4_8, double %ax_4_8)
  %ab_4_8 = bitcast double %ar_4_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 48, i64 %ab_4_8)
  %fy_4_8 = bitcast i32 u0xBF800000 to float
  %fx_4_8 = bitcast i32 u0x40200000 to float
  %fr_4_8 = call float @llvm.atan2.f32(float %fy_4_8, float %fx_4_8)
  %fb_4_8 = bitcast float %fr_4_8 to i32
  %fz_4_8 = zext i32 %fb_4_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1048, i64 %fz_4_8)
  %ay_4_9 = bitcast i64 u0xBFF0000000000000 to double
  %ax_4_9 = bitcast i64 u0xC004000000000000 to double
  %ar_4_9 = call double @llvm.atan2.f64(double %ay_4_9, double %ax_4_9)
  %ab_4_9 = bitcast double %ar_4_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 49, i64 %ab_4_9)
  %fy_4_9 = bitcast i32 u0xBF800000 to float
  %fx_4_9 = bitcast i32 u0xC0200000 to float
  %fr_4_9 = call float @llvm.atan2.f32(float %fy_4_9, float %fx_4_9)
  %fb_4_9 = bitcast float %fr_4_9 to i32
  %fz_4_9 = zext i32 %fb_4_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1049, i64 %fz_4_9)
  %ay_5_1 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_1 = bitcast i64 u0x0000000000000000 to double
  %ar_5_1 = call double @llvm.atan2.f64(double %ay_5_1, double %ax_5_1)
  %ab_5_1 = bitcast double %ar_5_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 51, i64 %ab_5_1)
  %fy_5_1 = bitcast i32 u0x7F800000 to float
  %fx_5_1 = bitcast i32 u0x00000000 to float
  %fr_5_1 = call float @llvm.atan2.f32(float %fy_5_1, float %fx_5_1)
  %fb_5_1 = bitcast float %fr_5_1 to i32
  %fz_5_1 = zext i32 %fb_5_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1051, i64 %fz_5_1)
  %ay_5_2 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_2 = bitcast i64 u0x8000000000000000 to double
  %ar_5_2 = call double @llvm.atan2.f64(double %ay_5_2, double %ax_5_2)
  %ab_5_2 = bitcast double %ar_5_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 52, i64 %ab_5_2)
  %fy_5_2 = bitcast i32 u0x7F800000 to float
  %fx_5_2 = bitcast i32 u0x80000000 to float
  %fr_5_2 = call float @llvm.atan2.f32(float %fy_5_2, float %fx_5_2)
  %fb_5_2 = bitcast float %fr_5_2 to i32
  %fz_5_2 = zext i32 %fb_5_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1052, i64 %fz_5_2)
  %ay_5_3 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_5_3 = call double @llvm.atan2.f64(double %ay_5_3, double %ax_5_3)
  %ab_5_3 = bitcast double %ar_5_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 53, i64 %ab_5_3)
  %fy_5_3 = bitcast i32 u0x7F800000 to float
  %fx_5_3 = bitcast i32 u0x3F800000 to float
  %fr_5_3 = call float @llvm.atan2.f32(float %fy_5_3, float %fx_5_3)
  %fb_5_3 = bitcast float %fr_5_3 to i32
  %fz_5_3 = zext i32 %fb_5_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1053, i64 %fz_5_3)
  %ay_5_4 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_5_4 = call double @llvm.atan2.f64(double %ay_5_4, double %ax_5_4)
  %ab_5_4 = bitcast double %ar_5_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 54, i64 %ab_5_4)
  %fy_5_4 = bitcast i32 u0x7F800000 to float
  %fx_5_4 = bitcast i32 u0xBF800000 to float
  %fr_5_4 = call float @llvm.atan2.f32(float %fy_5_4, float %fx_5_4)
  %fb_5_4 = bitcast float %fr_5_4 to i32
  %fz_5_4 = zext i32 %fb_5_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1054, i64 %fz_5_4)
  %ay_5_5 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_5_5 = call double @llvm.atan2.f64(double %ay_5_5, double %ax_5_5)
  %ab_5_5 = bitcast double %ar_5_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 55, i64 %ab_5_5)
  %fy_5_5 = bitcast i32 u0x7F800000 to float
  %fx_5_5 = bitcast i32 u0x7F800000 to float
  %fr_5_5 = call float @llvm.atan2.f32(float %fy_5_5, float %fx_5_5)
  %fb_5_5 = bitcast float %fr_5_5 to i32
  %fz_5_5 = zext i32 %fb_5_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1055, i64 %fz_5_5)
  %ay_5_6 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_5_6 = call double @llvm.atan2.f64(double %ay_5_6, double %ax_5_6)
  %ab_5_6 = bitcast double %ar_5_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 56, i64 %ab_5_6)
  %fy_5_6 = bitcast i32 u0x7F800000 to float
  %fx_5_6 = bitcast i32 u0xFF800000 to float
  %fr_5_6 = call float @llvm.atan2.f32(float %fy_5_6, float %fx_5_6)
  %fb_5_6 = bitcast float %fr_5_6 to i32
  %fz_5_6 = zext i32 %fb_5_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1056, i64 %fz_5_6)
  %ay_5_7 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_5_7 = call double @llvm.atan2.f64(double %ay_5_7, double %ax_5_7)
  %ab_5_7 = bitcast double %ar_5_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 57, i64 %ab_5_7)
  %fy_5_7 = bitcast i32 u0x7F800000 to float
  %fx_5_7 = bitcast i32 u0x7FC00000 to float
  %fr_5_7 = call float @llvm.atan2.f32(float %fy_5_7, float %fx_5_7)
  %fb_5_7 = bitcast float %fr_5_7 to i32
  %fz_5_7 = zext i32 %fb_5_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1057, i64 %fz_5_7)
  %ay_5_8 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_8 = bitcast i64 u0x4004000000000000 to double
  %ar_5_8 = call double @llvm.atan2.f64(double %ay_5_8, double %ax_5_8)
  %ab_5_8 = bitcast double %ar_5_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 58, i64 %ab_5_8)
  %fy_5_8 = bitcast i32 u0x7F800000 to float
  %fx_5_8 = bitcast i32 u0x40200000 to float
  %fr_5_8 = call float @llvm.atan2.f32(float %fy_5_8, float %fx_5_8)
  %fb_5_8 = bitcast float %fr_5_8 to i32
  %fz_5_8 = zext i32 %fb_5_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1058, i64 %fz_5_8)
  %ay_5_9 = bitcast i64 u0x7FF0000000000000 to double
  %ax_5_9 = bitcast i64 u0xC004000000000000 to double
  %ar_5_9 = call double @llvm.atan2.f64(double %ay_5_9, double %ax_5_9)
  %ab_5_9 = bitcast double %ar_5_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 59, i64 %ab_5_9)
  %fy_5_9 = bitcast i32 u0x7F800000 to float
  %fx_5_9 = bitcast i32 u0xC0200000 to float
  %fr_5_9 = call float @llvm.atan2.f32(float %fy_5_9, float %fx_5_9)
  %fb_5_9 = bitcast float %fr_5_9 to i32
  %fz_5_9 = zext i32 %fb_5_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1059, i64 %fz_5_9)
  %ay_6_1 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_1 = bitcast i64 u0x0000000000000000 to double
  %ar_6_1 = call double @llvm.atan2.f64(double %ay_6_1, double %ax_6_1)
  %ab_6_1 = bitcast double %ar_6_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 61, i64 %ab_6_1)
  %fy_6_1 = bitcast i32 u0xFF800000 to float
  %fx_6_1 = bitcast i32 u0x00000000 to float
  %fr_6_1 = call float @llvm.atan2.f32(float %fy_6_1, float %fx_6_1)
  %fb_6_1 = bitcast float %fr_6_1 to i32
  %fz_6_1 = zext i32 %fb_6_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1061, i64 %fz_6_1)
  %ay_6_2 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_2 = bitcast i64 u0x8000000000000000 to double
  %ar_6_2 = call double @llvm.atan2.f64(double %ay_6_2, double %ax_6_2)
  %ab_6_2 = bitcast double %ar_6_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 62, i64 %ab_6_2)
  %fy_6_2 = bitcast i32 u0xFF800000 to float
  %fx_6_2 = bitcast i32 u0x80000000 to float
  %fr_6_2 = call float @llvm.atan2.f32(float %fy_6_2, float %fx_6_2)
  %fb_6_2 = bitcast float %fr_6_2 to i32
  %fz_6_2 = zext i32 %fb_6_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1062, i64 %fz_6_2)
  %ay_6_3 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_6_3 = call double @llvm.atan2.f64(double %ay_6_3, double %ax_6_3)
  %ab_6_3 = bitcast double %ar_6_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 63, i64 %ab_6_3)
  %fy_6_3 = bitcast i32 u0xFF800000 to float
  %fx_6_3 = bitcast i32 u0x3F800000 to float
  %fr_6_3 = call float @llvm.atan2.f32(float %fy_6_3, float %fx_6_3)
  %fb_6_3 = bitcast float %fr_6_3 to i32
  %fz_6_3 = zext i32 %fb_6_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1063, i64 %fz_6_3)
  %ay_6_4 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_6_4 = call double @llvm.atan2.f64(double %ay_6_4, double %ax_6_4)
  %ab_6_4 = bitcast double %ar_6_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 64, i64 %ab_6_4)
  %fy_6_4 = bitcast i32 u0xFF800000 to float
  %fx_6_4 = bitcast i32 u0xBF800000 to float
  %fr_6_4 = call float @llvm.atan2.f32(float %fy_6_4, float %fx_6_4)
  %fb_6_4 = bitcast float %fr_6_4 to i32
  %fz_6_4 = zext i32 %fb_6_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1064, i64 %fz_6_4)
  %ay_6_5 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_6_5 = call double @llvm.atan2.f64(double %ay_6_5, double %ax_6_5)
  %ab_6_5 = bitcast double %ar_6_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 65, i64 %ab_6_5)
  %fy_6_5 = bitcast i32 u0xFF800000 to float
  %fx_6_5 = bitcast i32 u0x7F800000 to float
  %fr_6_5 = call float @llvm.atan2.f32(float %fy_6_5, float %fx_6_5)
  %fb_6_5 = bitcast float %fr_6_5 to i32
  %fz_6_5 = zext i32 %fb_6_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1065, i64 %fz_6_5)
  %ay_6_6 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_6_6 = call double @llvm.atan2.f64(double %ay_6_6, double %ax_6_6)
  %ab_6_6 = bitcast double %ar_6_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 66, i64 %ab_6_6)
  %fy_6_6 = bitcast i32 u0xFF800000 to float
  %fx_6_6 = bitcast i32 u0xFF800000 to float
  %fr_6_6 = call float @llvm.atan2.f32(float %fy_6_6, float %fx_6_6)
  %fb_6_6 = bitcast float %fr_6_6 to i32
  %fz_6_6 = zext i32 %fb_6_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1066, i64 %fz_6_6)
  %ay_6_7 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_6_7 = call double @llvm.atan2.f64(double %ay_6_7, double %ax_6_7)
  %ab_6_7 = bitcast double %ar_6_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 67, i64 %ab_6_7)
  %fy_6_7 = bitcast i32 u0xFF800000 to float
  %fx_6_7 = bitcast i32 u0x7FC00000 to float
  %fr_6_7 = call float @llvm.atan2.f32(float %fy_6_7, float %fx_6_7)
  %fb_6_7 = bitcast float %fr_6_7 to i32
  %fz_6_7 = zext i32 %fb_6_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1067, i64 %fz_6_7)
  %ay_6_8 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_8 = bitcast i64 u0x4004000000000000 to double
  %ar_6_8 = call double @llvm.atan2.f64(double %ay_6_8, double %ax_6_8)
  %ab_6_8 = bitcast double %ar_6_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 68, i64 %ab_6_8)
  %fy_6_8 = bitcast i32 u0xFF800000 to float
  %fx_6_8 = bitcast i32 u0x40200000 to float
  %fr_6_8 = call float @llvm.atan2.f32(float %fy_6_8, float %fx_6_8)
  %fb_6_8 = bitcast float %fr_6_8 to i32
  %fz_6_8 = zext i32 %fb_6_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1068, i64 %fz_6_8)
  %ay_6_9 = bitcast i64 u0xFFF0000000000000 to double
  %ax_6_9 = bitcast i64 u0xC004000000000000 to double
  %ar_6_9 = call double @llvm.atan2.f64(double %ay_6_9, double %ax_6_9)
  %ab_6_9 = bitcast double %ar_6_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 69, i64 %ab_6_9)
  %fy_6_9 = bitcast i32 u0xFF800000 to float
  %fx_6_9 = bitcast i32 u0xC0200000 to float
  %fr_6_9 = call float @llvm.atan2.f32(float %fy_6_9, float %fx_6_9)
  %fb_6_9 = bitcast float %fr_6_9 to i32
  %fz_6_9 = zext i32 %fb_6_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1069, i64 %fz_6_9)
  %ay_7_1 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_1 = bitcast i64 u0x0000000000000000 to double
  %ar_7_1 = call double @llvm.atan2.f64(double %ay_7_1, double %ax_7_1)
  %ab_7_1 = bitcast double %ar_7_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 71, i64 %ab_7_1)
  %fy_7_1 = bitcast i32 u0x7FC00000 to float
  %fx_7_1 = bitcast i32 u0x00000000 to float
  %fr_7_1 = call float @llvm.atan2.f32(float %fy_7_1, float %fx_7_1)
  %fb_7_1 = bitcast float %fr_7_1 to i32
  %fz_7_1 = zext i32 %fb_7_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1071, i64 %fz_7_1)
  %ay_7_2 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_2 = bitcast i64 u0x8000000000000000 to double
  %ar_7_2 = call double @llvm.atan2.f64(double %ay_7_2, double %ax_7_2)
  %ab_7_2 = bitcast double %ar_7_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 72, i64 %ab_7_2)
  %fy_7_2 = bitcast i32 u0x7FC00000 to float
  %fx_7_2 = bitcast i32 u0x80000000 to float
  %fr_7_2 = call float @llvm.atan2.f32(float %fy_7_2, float %fx_7_2)
  %fb_7_2 = bitcast float %fr_7_2 to i32
  %fz_7_2 = zext i32 %fb_7_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1072, i64 %fz_7_2)
  %ay_7_3 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_7_3 = call double @llvm.atan2.f64(double %ay_7_3, double %ax_7_3)
  %ab_7_3 = bitcast double %ar_7_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 73, i64 %ab_7_3)
  %fy_7_3 = bitcast i32 u0x7FC00000 to float
  %fx_7_3 = bitcast i32 u0x3F800000 to float
  %fr_7_3 = call float @llvm.atan2.f32(float %fy_7_3, float %fx_7_3)
  %fb_7_3 = bitcast float %fr_7_3 to i32
  %fz_7_3 = zext i32 %fb_7_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1073, i64 %fz_7_3)
  %ay_7_4 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_7_4 = call double @llvm.atan2.f64(double %ay_7_4, double %ax_7_4)
  %ab_7_4 = bitcast double %ar_7_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 74, i64 %ab_7_4)
  %fy_7_4 = bitcast i32 u0x7FC00000 to float
  %fx_7_4 = bitcast i32 u0xBF800000 to float
  %fr_7_4 = call float @llvm.atan2.f32(float %fy_7_4, float %fx_7_4)
  %fb_7_4 = bitcast float %fr_7_4 to i32
  %fz_7_4 = zext i32 %fb_7_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1074, i64 %fz_7_4)
  %ay_7_5 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_7_5 = call double @llvm.atan2.f64(double %ay_7_5, double %ax_7_5)
  %ab_7_5 = bitcast double %ar_7_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 75, i64 %ab_7_5)
  %fy_7_5 = bitcast i32 u0x7FC00000 to float
  %fx_7_5 = bitcast i32 u0x7F800000 to float
  %fr_7_5 = call float @llvm.atan2.f32(float %fy_7_5, float %fx_7_5)
  %fb_7_5 = bitcast float %fr_7_5 to i32
  %fz_7_5 = zext i32 %fb_7_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1075, i64 %fz_7_5)
  %ay_7_6 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_7_6 = call double @llvm.atan2.f64(double %ay_7_6, double %ax_7_6)
  %ab_7_6 = bitcast double %ar_7_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 76, i64 %ab_7_6)
  %fy_7_6 = bitcast i32 u0x7FC00000 to float
  %fx_7_6 = bitcast i32 u0xFF800000 to float
  %fr_7_6 = call float @llvm.atan2.f32(float %fy_7_6, float %fx_7_6)
  %fb_7_6 = bitcast float %fr_7_6 to i32
  %fz_7_6 = zext i32 %fb_7_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1076, i64 %fz_7_6)
  %ay_7_7 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_7_7 = call double @llvm.atan2.f64(double %ay_7_7, double %ax_7_7)
  %ab_7_7 = bitcast double %ar_7_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 77, i64 %ab_7_7)
  %fy_7_7 = bitcast i32 u0x7FC00000 to float
  %fx_7_7 = bitcast i32 u0x7FC00000 to float
  %fr_7_7 = call float @llvm.atan2.f32(float %fy_7_7, float %fx_7_7)
  %fb_7_7 = bitcast float %fr_7_7 to i32
  %fz_7_7 = zext i32 %fb_7_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1077, i64 %fz_7_7)
  %ay_7_8 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_8 = bitcast i64 u0x4004000000000000 to double
  %ar_7_8 = call double @llvm.atan2.f64(double %ay_7_8, double %ax_7_8)
  %ab_7_8 = bitcast double %ar_7_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 78, i64 %ab_7_8)
  %fy_7_8 = bitcast i32 u0x7FC00000 to float
  %fx_7_8 = bitcast i32 u0x40200000 to float
  %fr_7_8 = call float @llvm.atan2.f32(float %fy_7_8, float %fx_7_8)
  %fb_7_8 = bitcast float %fr_7_8 to i32
  %fz_7_8 = zext i32 %fb_7_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1078, i64 %fz_7_8)
  %ay_7_9 = bitcast i64 u0x7FF8000000000000 to double
  %ax_7_9 = bitcast i64 u0xC004000000000000 to double
  %ar_7_9 = call double @llvm.atan2.f64(double %ay_7_9, double %ax_7_9)
  %ab_7_9 = bitcast double %ar_7_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 79, i64 %ab_7_9)
  %fy_7_9 = bitcast i32 u0x7FC00000 to float
  %fx_7_9 = bitcast i32 u0xC0200000 to float
  %fr_7_9 = call float @llvm.atan2.f32(float %fy_7_9, float %fx_7_9)
  %fb_7_9 = bitcast float %fr_7_9 to i32
  %fz_7_9 = zext i32 %fb_7_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1079, i64 %fz_7_9)
  %ay_8_1 = bitcast i64 u0x4004000000000000 to double
  %ax_8_1 = bitcast i64 u0x0000000000000000 to double
  %ar_8_1 = call double @llvm.atan2.f64(double %ay_8_1, double %ax_8_1)
  %ab_8_1 = bitcast double %ar_8_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 81, i64 %ab_8_1)
  %fy_8_1 = bitcast i32 u0x40200000 to float
  %fx_8_1 = bitcast i32 u0x00000000 to float
  %fr_8_1 = call float @llvm.atan2.f32(float %fy_8_1, float %fx_8_1)
  %fb_8_1 = bitcast float %fr_8_1 to i32
  %fz_8_1 = zext i32 %fb_8_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1081, i64 %fz_8_1)
  %ay_8_2 = bitcast i64 u0x4004000000000000 to double
  %ax_8_2 = bitcast i64 u0x8000000000000000 to double
  %ar_8_2 = call double @llvm.atan2.f64(double %ay_8_2, double %ax_8_2)
  %ab_8_2 = bitcast double %ar_8_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 82, i64 %ab_8_2)
  %fy_8_2 = bitcast i32 u0x40200000 to float
  %fx_8_2 = bitcast i32 u0x80000000 to float
  %fr_8_2 = call float @llvm.atan2.f32(float %fy_8_2, float %fx_8_2)
  %fb_8_2 = bitcast float %fr_8_2 to i32
  %fz_8_2 = zext i32 %fb_8_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1082, i64 %fz_8_2)
  %ay_8_3 = bitcast i64 u0x4004000000000000 to double
  %ax_8_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_8_3 = call double @llvm.atan2.f64(double %ay_8_3, double %ax_8_3)
  %ab_8_3 = bitcast double %ar_8_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 83, i64 %ab_8_3)
  %fy_8_3 = bitcast i32 u0x40200000 to float
  %fx_8_3 = bitcast i32 u0x3F800000 to float
  %fr_8_3 = call float @llvm.atan2.f32(float %fy_8_3, float %fx_8_3)
  %fb_8_3 = bitcast float %fr_8_3 to i32
  %fz_8_3 = zext i32 %fb_8_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1083, i64 %fz_8_3)
  %ay_8_4 = bitcast i64 u0x4004000000000000 to double
  %ax_8_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_8_4 = call double @llvm.atan2.f64(double %ay_8_4, double %ax_8_4)
  %ab_8_4 = bitcast double %ar_8_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 84, i64 %ab_8_4)
  %fy_8_4 = bitcast i32 u0x40200000 to float
  %fx_8_4 = bitcast i32 u0xBF800000 to float
  %fr_8_4 = call float @llvm.atan2.f32(float %fy_8_4, float %fx_8_4)
  %fb_8_4 = bitcast float %fr_8_4 to i32
  %fz_8_4 = zext i32 %fb_8_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1084, i64 %fz_8_4)
  %ay_8_5 = bitcast i64 u0x4004000000000000 to double
  %ax_8_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_8_5 = call double @llvm.atan2.f64(double %ay_8_5, double %ax_8_5)
  %ab_8_5 = bitcast double %ar_8_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 85, i64 %ab_8_5)
  %fy_8_5 = bitcast i32 u0x40200000 to float
  %fx_8_5 = bitcast i32 u0x7F800000 to float
  %fr_8_5 = call float @llvm.atan2.f32(float %fy_8_5, float %fx_8_5)
  %fb_8_5 = bitcast float %fr_8_5 to i32
  %fz_8_5 = zext i32 %fb_8_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1085, i64 %fz_8_5)
  %ay_8_6 = bitcast i64 u0x4004000000000000 to double
  %ax_8_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_8_6 = call double @llvm.atan2.f64(double %ay_8_6, double %ax_8_6)
  %ab_8_6 = bitcast double %ar_8_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 86, i64 %ab_8_6)
  %fy_8_6 = bitcast i32 u0x40200000 to float
  %fx_8_6 = bitcast i32 u0xFF800000 to float
  %fr_8_6 = call float @llvm.atan2.f32(float %fy_8_6, float %fx_8_6)
  %fb_8_6 = bitcast float %fr_8_6 to i32
  %fz_8_6 = zext i32 %fb_8_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1086, i64 %fz_8_6)
  %ay_8_7 = bitcast i64 u0x4004000000000000 to double
  %ax_8_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_8_7 = call double @llvm.atan2.f64(double %ay_8_7, double %ax_8_7)
  %ab_8_7 = bitcast double %ar_8_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 87, i64 %ab_8_7)
  %fy_8_7 = bitcast i32 u0x40200000 to float
  %fx_8_7 = bitcast i32 u0x7FC00000 to float
  %fr_8_7 = call float @llvm.atan2.f32(float %fy_8_7, float %fx_8_7)
  %fb_8_7 = bitcast float %fr_8_7 to i32
  %fz_8_7 = zext i32 %fb_8_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1087, i64 %fz_8_7)
  %ay_8_8 = bitcast i64 u0x4004000000000000 to double
  %ax_8_8 = bitcast i64 u0x4004000000000000 to double
  %ar_8_8 = call double @llvm.atan2.f64(double %ay_8_8, double %ax_8_8)
  %ab_8_8 = bitcast double %ar_8_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 88, i64 %ab_8_8)
  %fy_8_8 = bitcast i32 u0x40200000 to float
  %fx_8_8 = bitcast i32 u0x40200000 to float
  %fr_8_8 = call float @llvm.atan2.f32(float %fy_8_8, float %fx_8_8)
  %fb_8_8 = bitcast float %fr_8_8 to i32
  %fz_8_8 = zext i32 %fb_8_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1088, i64 %fz_8_8)
  %ay_8_9 = bitcast i64 u0x4004000000000000 to double
  %ax_8_9 = bitcast i64 u0xC004000000000000 to double
  %ar_8_9 = call double @llvm.atan2.f64(double %ay_8_9, double %ax_8_9)
  %ab_8_9 = bitcast double %ar_8_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 89, i64 %ab_8_9)
  %fy_8_9 = bitcast i32 u0x40200000 to float
  %fx_8_9 = bitcast i32 u0xC0200000 to float
  %fr_8_9 = call float @llvm.atan2.f32(float %fy_8_9, float %fx_8_9)
  %fb_8_9 = bitcast float %fr_8_9 to i32
  %fz_8_9 = zext i32 %fb_8_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1089, i64 %fz_8_9)
  %ay_9_1 = bitcast i64 u0xC004000000000000 to double
  %ax_9_1 = bitcast i64 u0x0000000000000000 to double
  %ar_9_1 = call double @llvm.atan2.f64(double %ay_9_1, double %ax_9_1)
  %ab_9_1 = bitcast double %ar_9_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 91, i64 %ab_9_1)
  %fy_9_1 = bitcast i32 u0xC0200000 to float
  %fx_9_1 = bitcast i32 u0x00000000 to float
  %fr_9_1 = call float @llvm.atan2.f32(float %fy_9_1, float %fx_9_1)
  %fb_9_1 = bitcast float %fr_9_1 to i32
  %fz_9_1 = zext i32 %fb_9_1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1091, i64 %fz_9_1)
  %ay_9_2 = bitcast i64 u0xC004000000000000 to double
  %ax_9_2 = bitcast i64 u0x8000000000000000 to double
  %ar_9_2 = call double @llvm.atan2.f64(double %ay_9_2, double %ax_9_2)
  %ab_9_2 = bitcast double %ar_9_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 92, i64 %ab_9_2)
  %fy_9_2 = bitcast i32 u0xC0200000 to float
  %fx_9_2 = bitcast i32 u0x80000000 to float
  %fr_9_2 = call float @llvm.atan2.f32(float %fy_9_2, float %fx_9_2)
  %fb_9_2 = bitcast float %fr_9_2 to i32
  %fz_9_2 = zext i32 %fb_9_2 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1092, i64 %fz_9_2)
  %ay_9_3 = bitcast i64 u0xC004000000000000 to double
  %ax_9_3 = bitcast i64 u0x3FF0000000000000 to double
  %ar_9_3 = call double @llvm.atan2.f64(double %ay_9_3, double %ax_9_3)
  %ab_9_3 = bitcast double %ar_9_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 93, i64 %ab_9_3)
  %fy_9_3 = bitcast i32 u0xC0200000 to float
  %fx_9_3 = bitcast i32 u0x3F800000 to float
  %fr_9_3 = call float @llvm.atan2.f32(float %fy_9_3, float %fx_9_3)
  %fb_9_3 = bitcast float %fr_9_3 to i32
  %fz_9_3 = zext i32 %fb_9_3 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1093, i64 %fz_9_3)
  %ay_9_4 = bitcast i64 u0xC004000000000000 to double
  %ax_9_4 = bitcast i64 u0xBFF0000000000000 to double
  %ar_9_4 = call double @llvm.atan2.f64(double %ay_9_4, double %ax_9_4)
  %ab_9_4 = bitcast double %ar_9_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 94, i64 %ab_9_4)
  %fy_9_4 = bitcast i32 u0xC0200000 to float
  %fx_9_4 = bitcast i32 u0xBF800000 to float
  %fr_9_4 = call float @llvm.atan2.f32(float %fy_9_4, float %fx_9_4)
  %fb_9_4 = bitcast float %fr_9_4 to i32
  %fz_9_4 = zext i32 %fb_9_4 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1094, i64 %fz_9_4)
  %ay_9_5 = bitcast i64 u0xC004000000000000 to double
  %ax_9_5 = bitcast i64 u0x7FF0000000000000 to double
  %ar_9_5 = call double @llvm.atan2.f64(double %ay_9_5, double %ax_9_5)
  %ab_9_5 = bitcast double %ar_9_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 95, i64 %ab_9_5)
  %fy_9_5 = bitcast i32 u0xC0200000 to float
  %fx_9_5 = bitcast i32 u0x7F800000 to float
  %fr_9_5 = call float @llvm.atan2.f32(float %fy_9_5, float %fx_9_5)
  %fb_9_5 = bitcast float %fr_9_5 to i32
  %fz_9_5 = zext i32 %fb_9_5 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1095, i64 %fz_9_5)
  %ay_9_6 = bitcast i64 u0xC004000000000000 to double
  %ax_9_6 = bitcast i64 u0xFFF0000000000000 to double
  %ar_9_6 = call double @llvm.atan2.f64(double %ay_9_6, double %ax_9_6)
  %ab_9_6 = bitcast double %ar_9_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 96, i64 %ab_9_6)
  %fy_9_6 = bitcast i32 u0xC0200000 to float
  %fx_9_6 = bitcast i32 u0xFF800000 to float
  %fr_9_6 = call float @llvm.atan2.f32(float %fy_9_6, float %fx_9_6)
  %fb_9_6 = bitcast float %fr_9_6 to i32
  %fz_9_6 = zext i32 %fb_9_6 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1096, i64 %fz_9_6)
  %ay_9_7 = bitcast i64 u0xC004000000000000 to double
  %ax_9_7 = bitcast i64 u0x7FF8000000000000 to double
  %ar_9_7 = call double @llvm.atan2.f64(double %ay_9_7, double %ax_9_7)
  %ab_9_7 = bitcast double %ar_9_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 97, i64 %ab_9_7)
  %fy_9_7 = bitcast i32 u0xC0200000 to float
  %fx_9_7 = bitcast i32 u0x7FC00000 to float
  %fr_9_7 = call float @llvm.atan2.f32(float %fy_9_7, float %fx_9_7)
  %fb_9_7 = bitcast float %fr_9_7 to i32
  %fz_9_7 = zext i32 %fb_9_7 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1097, i64 %fz_9_7)
  %ay_9_8 = bitcast i64 u0xC004000000000000 to double
  %ax_9_8 = bitcast i64 u0x4004000000000000 to double
  %ar_9_8 = call double @llvm.atan2.f64(double %ay_9_8, double %ax_9_8)
  %ab_9_8 = bitcast double %ar_9_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 98, i64 %ab_9_8)
  %fy_9_8 = bitcast i32 u0xC0200000 to float
  %fx_9_8 = bitcast i32 u0x40200000 to float
  %fr_9_8 = call float @llvm.atan2.f32(float %fy_9_8, float %fx_9_8)
  %fb_9_8 = bitcast float %fr_9_8 to i32
  %fz_9_8 = zext i32 %fb_9_8 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1098, i64 %fz_9_8)
  %ay_9_9 = bitcast i64 u0xC004000000000000 to double
  %ax_9_9 = bitcast i64 u0xC004000000000000 to double
  %ar_9_9 = call double @llvm.atan2.f64(double %ay_9_9, double %ax_9_9)
  %ab_9_9 = bitcast double %ar_9_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 99, i64 %ab_9_9)
  %fy_9_9 = bitcast i32 u0xC0200000 to float
  %fx_9_9 = bitcast i32 u0xC0200000 to float
  %fr_9_9 = call float @llvm.atan2.f32(float %fy_9_9, float %fx_9_9)
  %fb_9_9 = bitcast float %fr_9_9 to i32
  %fz_9_9 = zext i32 %fb_9_9 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 1099, i64 %fz_9_9)
  ret i32 0
}
