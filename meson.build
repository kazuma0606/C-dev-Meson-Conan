project('c_dev_sample', 'c',
  version : '0.1.0',
  default_options : [
    'warning_level=3',
    'c_std=c99'
  ]
)

cc = meson.get_compiler('c')
inc = include_directories('include')

# Conan dependencies - use actual Conan paths
conan_root = 'C:/Users/yoshi/.conan2/p/b/cjson521697874f88c/p'
cjson_dep = declare_dependency(
  include_directories: include_directories(conan_root + '/include'),
  dependencies: cc.find_library('cjson', dirs: conan_root + '/lib')
)

# Main executable
main_sources = files('src/main.c')
executable('main', main_sources,
  include_directories : inc,
  dependencies : [cjson_dep],
  install : true
)

# Tests
test_sources = files('tests/test_main.c')
test_exe = executable('test_main', test_sources,
  include_directories : inc,
  dependencies : [cjson_dep],
  build_by_default : false
)

test('basic test', test_exe)