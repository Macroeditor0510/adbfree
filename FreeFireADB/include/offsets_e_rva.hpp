// ARMv7 (32 bits) | Offsets 58/66
// RVA candidato estatico: nao confirmado em memoria.
// game_class_rva = 0xA342EFC; suporte: 273 metodos
// Nomes de bones seguem o mapeamento VZX-COMPACT fornecido.
// Perfil parcial: nao inclui layouts nativos de camera/Unity/emulador.
#pragma once
#include <cstdint>
namespace DumpOffsets {
inline constexpr std::uint64_t game_current_game = 0x4; // CurrentMatchGame
inline constexpr std::uint64_t game_match = 0x50; // m_Match
inline constexpr std::uint64_t match_local_player = 0x94; // MHJCLOPOBAA
inline constexpr std::uint64_t match_entities = 0xC8; // NOLEDCGOJKC
// player_cached_transform: Offset indisponivel
// player_data_pool: Offset indisponivel
inline constexpr std::uint64_t player_team = 0x2D0; // <DJJMAHEIDID>k__BackingField
inline constexpr std::uint64_t player_nick_name = 0x31C; // BDHGDLFDHAL
inline constexpr std::uint64_t player_original_nick_name = 0x320; // OriginalNickName
inline constexpr std::uint64_t player_follow_camera = 0x494; // AHNCPOJPPCL
inline constexpr std::uint64_t player_head = 0x49C; // GBKFHDFCPMD
inline constexpr std::uint64_t player_legit_destination = 0x4A0; // COBFGNOIPMF
inline constexpr std::uint64_t player_legit_source = 0x4D0; // FFDPGNIKAEK
inline constexpr std::uint64_t camera_managed_camera = 0x18; // AFMGCAELKBD
// attributes_array: Offset indisponivel
// attributes_count: Offset indisponivel
// attributes_value: Offset indisponivel
inline constexpr std::uint64_t transform_node_transform = 0x8; // <PEGHKLKFBNK>k__BackingField
inline constexpr std::uint64_t managed_native_pointer = 0x8; // m_CachedPtr
inline constexpr std::uint64_t managed_string_length = 0x8; // _stringLength
inline constexpr std::uint64_t managed_string_data = 0xC; // _firstChar
inline constexpr std::uint64_t bone_right_hand = 0x498; // EPDCPFACIPG
inline constexpr std::uint64_t bone_head = 0x49C; // GBKFHDFCPMD
inline constexpr std::uint64_t bone_hip = 0x4A0; // COBFGNOIPMF
inline constexpr std::uint64_t bone_neck = 0x4A4; // FFFPCADFFGA
inline constexpr std::uint64_t bone_unidentified_04 = 0x4A8; // CBHHCCNKOND
inline constexpr std::uint64_t bone_unidentified_05 = 0x4AC; // CFMDINAGALM
inline constexpr std::uint64_t bone_root = 0x4B0; // IIPBIDIBJDK
inline constexpr std::uint64_t bone_unidentified_07 = 0x4B4; // EJJBPONNECG
inline constexpr std::uint64_t bone_left_ankle = 0x4B8; // GPIBDOCMHBE
inline constexpr std::uint64_t bone_right_ankle = 0x4BC; // EMNIJJCEKDD
inline constexpr std::uint64_t bone_left_foot = 0x4C0; // GMJLIMFHMAE
inline constexpr std::uint64_t bone_right_foot = 0x4C4; // JMHBBGIKBNO
inline constexpr std::uint64_t bone_left_hand = 0x4C8; // ONEIIEEJLOC
inline constexpr std::uint64_t bone_left_shoulder = 0x4D0; // FFDPGNIKAEK
inline constexpr std::uint64_t bone_right_shoulder = 0x4D4; // FOELKAHABCD
inline constexpr std::uint64_t bone_right_wrist = 0x4D8; // JLAECGNPCHC
inline constexpr std::uint64_t bone_left_wrist = 0x4DC; // CLCEEJMGBGE
inline constexpr std::uint64_t bone_right_elbow = 0x4E0; // DJAOGHBOBOJ
inline constexpr std::uint64_t bone_left_elbow = 0x4E4; // IMLDFGHNLBP
inline constexpr std::uint64_t bone_unidentified_19 = 0x6B8; // NCCNDGLMCPO
inline constexpr std::uint64_t bone_unidentified_20 = 0x6BC; // GFCGCJHALMF
inline constexpr std::uint64_t bone_unidentified_21 = 0x6C0; // DCIAIIFBKKO
inline constexpr std::uint64_t bone_unidentified_22 = 0x6C4; // LHICEKMGJOB
inline constexpr std::uint64_t bone_unidentified_23 = 0x6C8; // EPMOHABCMOL
inline constexpr std::uint64_t bone_unidentified_24 = 0x6CC; // FGNPFOOCBID
inline constexpr std::uint64_t bone_unidentified_25 = 0x6D0; // HCKGMOKBBLF
inline constexpr std::uint64_t bone_unidentified_26 = 0x1808; // LFIGLLJCDOG
inline constexpr std::uint64_t bone_unidentified_27 = 0x180C; // HOPHAMCLGOA
inline constexpr std::uint64_t bone_unidentified_28 = 0x1810; // BKDOIIEJBFI
inline constexpr std::uint64_t bone_unidentified_29 = 0x1814; // BOHFADPGJKH
inline constexpr std::uint64_t bone_unidentified_30 = 0x1818; // FKHGDFCPCFE
inline constexpr std::uint64_t bone_unidentified_31 = 0x181C; // KMMMDCDJOLD
inline constexpr std::uint64_t bone_unidentified_32 = 0x1820; // FCFGLFMIBOO
inline constexpr std::uint64_t bone_unidentified_33 = 0x1824; // BDJLHMNECMA
inline constexpr std::uint64_t bone_unidentified_34 = 0x1828; // DLAHJBJFMCF
inline constexpr std::uint64_t player_avatar_manager = 0x504; // GGJOLDEEIEN
inline constexpr std::uint64_t avatar_instance = 0xA8; // LHEDBMJJOLM
// avatar_is_visible: Offset indisponivel
inline constexpr std::uint64_t magnet_is_firing = 0x58C; // <AHDLLHMLNFI>k__BackingField
inline constexpr std::uint64_t magnet_colliders = 0x7B4; // DKJDPLPJNOO
inline constexpr std::uint64_t magnet_is_female = 0x830; // <JMCOPDKKLDP>k__BackingField
inline constexpr std::uint64_t magnet_main_camera_transform = 0x28C; // MainCameraTransform
inline constexpr std::uint64_t magnet_shadow_state = 0x1A60; // m_ShadowState
// magnet_start_position: Ambiguo
// magnet_end_position: Ambiguo
}
