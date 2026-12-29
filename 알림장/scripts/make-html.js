// 웹앱(index.html)을 휴대폰용 프로젝트가 읽을 수 있는 mobile/html.js로 옮깁니다.
// 사용법: node scripts/make-html.js
const fs = require('fs');
const path = require('path');

const root = path.join(__dirname, '..');
const html = fs.readFileSync(path.join(root, 'index.html'), 'utf8');
const text = JSON.stringify(html).replace(/\u2028/g, '\\u2028').replace(/\u2029/g, '\\u2029');

fs.writeFileSync(
  path.join(root, 'mobile', 'html.js'),
  '// index.html에서 자동으로 만든 파일입니다. 직접 고치지 말고 node scripts/make-html.js를 실행하세요.\n' +
    `export default ${text};\n`,
);
console.log(`mobile/html.js를 만들었습니다. (${html.length.toLocaleString()}자)`);
