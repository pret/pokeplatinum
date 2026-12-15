base_dir = meson.current_source_dir()

static_dir = 'static/'

static_names = [
    'plain',
    'water',
    'city',
    'forest',
    'mountain',
    'snow',
    'indoors_1',
    'indoors_2',
    'indoors_3',
    'cave_1',
    'cave_2',
    'cave_3',
    'aaron',
    'bertha',
    'flint',
    'lucian',
    'cynthia',
    'distortion_world',
    'battle_tower',
    'battle_factory',
    'battle_arcade',
    'battle_castle',
    'battle_hall',
]

static_pngs = []
static_pals = []

foreach static_name : static_names
    static_pngs += files(static_dir / f'@static_name@.png',)
    static_pals += files(static_dir / f'@static_name@_day.pal',)
    static_pals += files(static_dir / f'@static_name@_evening.pal',)
    static_pals += files(static_dir / f'@static_name@_night.pal',)
endforeach

static_files = [
    lz_gen.process(
        static_dir / 'static.NSCR'
    ),
    ncgr_lz_gen.process(
        static_pngs,
        extra_args: [
            '-bitdepth', '8',
        ],
        preserve_path_from: base_dir,
    ),
    nclr_gen.process(
        static_pals,
        preserve_path_from: base_dir,
    ),
]


move_dir = 'move/'

move_nscrs = lz_gen.process(files(
        move_dir / 'agility.NSCR',
        move_dir / 'mega_kick_player_attack.NSCR',
        move_dir / 'mega_kick_enemy_attack.NSCR',
        move_dir / 'mega_kick_contest.NSCR',
        move_dir / 'double_edge_player_attack.NSCR',
        move_dir / 'double_edge_enemy_attack.NSCR',
        move_dir / 'double_edge_contest.NSCR',
        move_dir / 'hydro_pump.NSCR',
        move_dir / 'hyper_beam.NSCR',
        move_dir / 'unused_073.NSCR',
        move_dir / 'unused_074.NSCR',
        move_dir / 'unused_075.NSCR',
        move_dir / 'unused_077.NSCR',
        move_dir / 'seismic_toss.NSCR',
        move_dir / 'thunder_contest.NSCR',
        move_dir / 'thunder.NSCR',
        move_dir / 'fissure.NSCR',
        move_dir / 'unused_084.NSCR',
        move_dir / 'confusion_player_attack.NSCR',
        move_dir / 'confusion_enemy_attack.NSCR',
        move_dir / 'confusion_contest.NSCR',
        move_dir / 'psychic.NSCR',
        move_dir / 'selfdestruct_player_attack.NSCR',
        move_dir / 'selfdestruct_enemy_attack.NSCR',
        move_dir / 'selfdestruct_contest.NSCR',
        move_dir / 'fire_blast_player_attack.NSCR',
        move_dir / 'fire_blast_enemy_attack.NSCR',
        move_dir / 'fire_blast_contest.NSCR',
        move_dir / 'waterfall.NSCR',
        move_dir / 'nightmare.NSCR',
        move_dir / 'aeroblast_contest.NSCR',
        move_dir / 'aeroblast.NSCR',
        move_dir / 'unused_107.NSCR',
        move_dir / 'unused_108.NSCR',
        move_dir / 'unused_109.NSCR',
        move_dir / 'zap_cannon.NSCR',
        move_dir / 'outrage.NSCR',
        move_dir / 'moonlight.NSCR',
        move_dir / 'focus_punch_player_attack.NSCR',
        move_dir / 'focus_punch_enemy_attack.NSCR',
        move_dir / 'focus_punch_contest.NSCR',
        move_dir / 'cosmic_power.NSCR',
        move_dir / 'fly.NSCR',
        move_dir / 'frenzy_plant.NSCR',
        move_dir / 'unused_127.NSCR',
        move_dir / 'whirlpool_contest.NSCR',
        move_dir / 'whirlpool.NSCR',
        move_dir / 'close_combat.NSCR',
        move_dir / 'close_combat_contest.NSCR',
        move_dir / 'trick_room.NSCR',
        move_dir / 'unused_136.NSCR',
        move_dir / 'unused_137.NSCR',
        move_dir / 'leaf_storm.NSCR',
        move_dir / 'rock_wrecker.NSCR',
        move_dir / 'head_smash_player_attack.NSCR',
        move_dir / 'head_smash_enemy_attack.NSCR',
        move_dir / 'head_smash_contest.NSCR',
        move_dir / 'spacial_rend_player_attack.NSCR',
        move_dir / 'spacial_rend_enemy_attack.NSCR',
        move_dir / 'spacial_rend_contest.NSCR',
        move_dir / 'lunar_dance.NSCR',
        move_dir / 'magma_storm.NSCR',
        move_dir / 'dark_void.NSCR',
        move_dir / 'unused_157.NSCR',
        move_dir / 'unused_158.NSCR',
        move_dir / 'unused_159.NSCR',
        move_dir / 'unused_162.NSCR',
        move_dir / 'surf_player_attack.NSCR',
        move_dir / 'surf_enemy_attack.NSCR',
        move_dir / 'blizzard_enemy_attack.NSCR',
        move_dir / 'blizzard_player_attack.NSCR',
    ),
    preserve_path_from: base_dir,
)

move_ncgrs = ncgr_lz_gen.process(files(
        move_dir / 'agility.png',
        move_dir / 'mega_kick.png',
        move_dir / 'double_edge.png',
        move_dir / 'hydro_pump.png',
        move_dir / 'hyper_beam.png',
        move_dir / 'seismic_toss.png',
        move_dir / 'thunder.png',
        move_dir / 'fissure.png',
        move_dir / 'confusion.png',
        move_dir / 'psychic.png',
        move_dir / 'selfdestruct.png',
        move_dir / 'fire_blast.png',
        move_dir / 'waterfall.png',
        move_dir / 'nightmare.png',
        move_dir / 'aeroblast.png',
        move_dir / 'zap_cannon.png',
        move_dir / 'outrage.png',
        move_dir / 'moonlight.png',
        move_dir / 'focus_punch.png',
        move_dir / 'cosmic_power.png',
        move_dir / 'fly.png',
        move_dir / 'frenzy_plant.png',
        move_dir / 'unused_126.png',
        move_dir / 'whirlpool.png',
        move_dir / 'close_combat.png',
        move_dir / 'trick_room.png',
        move_dir / 'unused_138.png',
        move_dir / 'leaf_storm.png',
        move_dir / 'rock_wrecker.png',
        move_dir / 'head_smash.png',
        move_dir / 'spacial_rend.png',
        move_dir / 'lunar_dance.png',
        move_dir / 'magma_storm.png',
        move_dir / 'dark_void.png',
        move_dir / 'unused_160.png',
        move_dir / 'unused_161.png',
        move_dir / 'surf.png',
        move_dir / 'blizzard.png',
    ),
    extra_args: [
        '-bitdepth', '4',
    ],
    preserve_path_from: base_dir,
)

move_nclrs = nclr_gen.process(files(
        move_dir / 'mega_kick.pal',
        move_dir / 'giga_impact.pal',
        move_dir / 'double_edge.pal',
        move_dir / 'power_whip.pal',
        move_dir / 'unused_328.pal',
        move_dir / 'hydro_pump.pal',
        move_dir / 'aura_sphere.pal',
        move_dir / 'focus_blast.pal',
        move_dir / 'gunk_shot.pal',
        move_dir / 'hyper_beam.pal',
        move_dir / 'unused_296.pal',
        move_dir / 'hydro_cannon.pal',
        move_dir / 'brave_bird.pal',
        move_dir / 'thunder.pal',
        move_dir / 'selfdestruct.pal',
        move_dir / 'fire_blast.pal',
        move_dir / 'waterfall.pal',
        move_dir / 'nightmare.pal',
        move_dir / 'aeroblast.pal',
        move_dir / 'zap_cannon.pal',
        move_dir / 'volt_tackle.pal',
        move_dir / 'outrage.pal',
        move_dir / 'sacred_fire.pal',
        move_dir / 'focus_punch.pal',
        move_dir / 'frenzy_plant.pal',
        move_dir / 'whirlpool.pal',
        move_dir / 'close_combat.pal',
        move_dir / 'unused_323.pal',
        move_dir / 'leaf_storm.pal',
        move_dir / 'rock_wrecker.pal',
        move_dir / 'head_smash.pal',
        move_dir / 'spacial_rend.pal',
        move_dir / 'lunar_dance.pal',
        move_dir / 'magma_storm.pal',
        move_dir / 'dark_void.pal',
        move_dir / 'unused_334.pal',
        move_dir / 'unused_335.pal',
        move_dir / 'agility.pal',
        move_dir / 'surf.pal',
        move_dir / 'muddy_water.pal',
        move_dir / 'blizzard.pal',
        move_dir / 'seismic_toss.pal',
        move_dir / 'psychic.pal',
        move_dir / 'fissure.pal',
        move_dir / 'moonlight.pal',
        move_dir / 'fly.pal',
        move_dir / 'cosmic_power.pal',
        move_dir / 'trick_room.pal',
        move_dir / 'unused_316.pal',
    ),
    extra_args: [
        '-bitdepth', '4',
        '-nopad',
        '-invertsize',
        '-pcmp', '-start', '9'
    ],
    preserve_path_from: base_dir,
)

move_files = [
    move_nscrs,
    move_ncgrs,
    move_nclrs,
    copy_gen.process(move_dir / 'confusion.NCLR', preserve_path_from: base_dir),
    # the palette for confusion cannot be dumped as a JASC-PAL file,
    # because nitrogfx does not support writing non-sequential values
    # to the PCMP chunk in an NCLR file
]


stat_change_dir = 'stat_change/'

stat_change_pngs = files(
    stat_change_dir / 'up.png',
    stat_change_dir / 'down.png',
    stat_change_dir / 'heal.png',
    stat_change_dir / 'metal.png',
)

stat_change_files = [
    lz_gen.process(files(
            stat_change_dir / 'up.NSCR',
            stat_change_dir / 'down.NSCR',
            stat_change_dir / 'heal.NSCR',
            stat_change_dir / 'metal.NSCR',
        ),
        preserve_path_from: base_dir,
    ),
    ncgr_lz_gen.process(stat_change_pngs,
        extra_args: [
            '-bitdepth', '4',
        ],
        preserve_path_from: base_dir,
    ),
    nclr_gen.process(stat_change_pngs,
        extra_args: [
            '-bitdepth', '4',
            '-nopad',
            '-invertsize',
            '-pcmp', '-start', '8'
        ],
        preserve_path_from: base_dir,
    ),
]


ui_dir = 'ui/'

ui_bg_names = [
    'plain',
    'water',
    'city',
    'forest',
    'mountain',
    'snow',
    'indoors_1',
    'indoors_2',
    'indoors_3',
    'cave_1',
    'cave_2',
    'cave_3',
    'aaron',
    'bertha',
    'flint',
    'lucian',
    'cynthia',
]

ui_bg_pals = []

foreach ui_bg_name : ui_bg_names
    ui_bg_pals += files(
        ui_dir / f'bg_@ui_bg_name@.pal',
        ui_dir / f'bg_speed_up_@ui_bg_name@.pal',
    )
endforeach

ui_files = [
    lz_gen.process(files(
            ui_dir / 'buttons_fight_bag_run_pokemon.NSCR',
            ui_dir / 'button_moves_cancel.NSCR',
            ui_dir / 'button_targets_cancel.NSCR',
            ui_dir / 'buttons_yes_no.NSCR',
            ui_dir / 'button_stop.NSCR',
            ui_dir / 'silhouette_moves.NSCR',
            ui_dir / 'indicators_targets.NSCR',
            ui_dir / 'logo_poke_ball.NSCR',
            ui_dir / 'logo_battle_frontier.NSCR',
        ),
        preserve_path_from: base_dir,
    ),
    ncgr_lz_gen.process(files(
            ui_dir / 'default.png',
            ui_dir / 'battle_frontier.png',
        ),
        extra_args: [
            '-bitdepth', '4',
        ],
        preserve_path_from: base_dir,
    ),
    nclr_gen.process(files(
            ui_dir / 'default.png',
            ui_dir / 'battle_frontier.png',
        ),
        extra_args: [
            '-bitdepth', '4',
        ],
        preserve_path_from: base_dir,
    ),
    nclr_gen.process(ui_bg_pals,
        extra_args: [
            '-bitdepth', '4',
        ],
        preserve_path_from: base_dir,
    ),
    nclr_gen.process(files(
            ui_dir / 'bg_distortion_world.pal',
            ui_dir / 'bg_speed_up_distortion_world.pal',
            ui_dir / 'bg_speed_up_battle_frontier.pal',
        ),
        extra_args: [
            '-bitdepth', '4',
            '-nopad',
            '-invertsize',
            '-pcmp',
        ],
        preserve_path_from: base_dir,
    ),
]


pokemon_sprite_files = copy_gen.process(files(
        'pokemon_sprite/small.NSCR',
        'pokemon_sprite/small_flipped.NSCR',
        'pokemon_sprite/large.NSCR',
        'pokemon_sprite/large_flipped.NSCR',
    ),
    preserve_path_from: base_dir
)


unused_dir = 'unused'

unused_files = copy_gen.process(files(
    unused_dir / 'unused_000.NCGR.lz',
    unused_dir / 'unused_001.NSCR.lz',
    unused_dir / 'unused_026.NCGR.lz',
    unused_dir / 'unused_027.NSCR.lz',
    unused_dir / 'unused_029.NCGR.lz',
    unused_dir / 'unused_030.NCGR.lz',
    unused_dir / 'unused_031.NCGR.lz',
    unused_dir / 'unused_032.NCGR.lz',
    unused_dir / 'unused_033.NCGR.lz',
    unused_dir / 'unused_034.NCGR.lz',
    unused_dir / 'unused_035.NCGR.lz',
    unused_dir / 'unused_036.NCGR.lz',
    unused_dir / 'unused_037.NCGR.lz',
    unused_dir / 'unused_038.NCGR.lz',
    unused_dir / 'unused_039.NCGR.lz',
    unused_dir / 'unused_040.NCGR.lz',
    unused_dir / 'unused_041.NSCR.lz',
    unused_dir / 'unused_050.NCGR.lz',
    unused_dir / 'unused_051.NCGR.lz',
    unused_dir / 'unused_171.NCLR',
    unused_dir / 'unused_241.NCLR',
    unused_dir / 'unused_260.NCLR',
    unused_dir / 'unused_261.NCLR',
    unused_dir / 'unused_266.NCLR',
))

background_narc = custom_target('background.narc',
    output: [
        'background.narc',
        'background.naix',
    ],
    input: [
        static_files,
        move_files,
        stat_change_files,
        ui_files,
        pokemon_sprite_files,
        unused_files,
    ],
    command: [
        nitroarc_exe,
        '--create',
        '--index',
        '--files-from', files('background.order'),
        '--file', '@OUTPUT0@',
        '@PRIVATE_DIR@',
    ]
)

nitrofs_files += background_narc
naix_headers += background_narc[1]

